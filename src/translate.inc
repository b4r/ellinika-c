/* Translate source spelling without running a preprocessor. Only significant
   tokens get records. The gaps (including comments) are copied verbatim. */
enum TrKind { TR_WORD, TR_SCOPE, TR_OTHER, TR_SHIM, TR_INCLUDE, TR_WRAPPER, TR_LITERAL };
struct TrToken {
    size_t start, end;
    enum TrKind kind;
    bool directive;
    const char *replacement;
    const char *second_header;
};
struct TrSource {
    const char *s;
    size_t len, bom, insert, method_start;
    struct TrToken *tokens;
    size_t count, capacity;
    bool cpp, greek, umbrella, vocabulary, module_unit, global_fragment;
    bool method_header, method_used;
    const char *receivers;
};

static bool tr_equal(const char *p,size_t n,const char *name){
    return strlen(name)==n && !memcmp(p,name,n);
}

static bool tr_is(const struct TrSource *src,size_t i,const char *name){
    if(i>=src->count)return false;
    const struct TrToken *t=&src->tokens[i];
    return tr_equal(src->s+t->start,t->end-t->start,name);
}

static bool tr_add(struct TrSource *src,size_t a,size_t b,enum TrKind kind,bool directive){
    if(src->count==src->capacity){
        if(src->capacity>SIZE_MAX/2/sizeof(struct TrToken))return false;
        size_t cap=src->capacity?src->capacity*2:128;
        struct TrToken *next=realloc(src->tokens,cap*sizeof(*next));
        if(!next)return false;
        src->tokens=next;
        src->capacity=cap;
    }
    src->tokens[src->count++]=(struct TrToken){a,b,kind,directive,NULL,NULL};
    return true;
}

/* Match only shipped files. An include such as "project/ellinika.h" or
   "ellinika-c/user.h" must survive a translation. */
static bool tr_shim(struct TrSource *src,const char *p,size_t n){
    const char dir[]="ellinika-c/";
    if(n>=sizeof(dir)-1 && !memcmp(p,dir,sizeof(dir)-1)){
        p+=sizeof(dir)-1;
        n-=sizeof(dir)-1;
    }
    char path[160];
    if(n>100 || memchr(p,'/',n))return false;
    snprintf(path,sizeof(path),"include/ellinika-c/%.*s",(int)n,p);
    if(!find_resource(path))return false;
    src->greek=true;
    if(tr_equal(p,n,"ellinika_members.hpp") && !src->method_header){
        src->method_header=src->umbrella=true;
        src->method_start=src->count;
    }
    if(tr_equal(p,n,"ellinika_translate.h"))src->vocabulary=true;
    if(tr_equal(p,n,"ellinika.h") || tr_equal(p,n,"ελληνικά.h") ||
       tr_equal(p,n,"ellinika.hpp") || tr_equal(p,n,"ελληνικά.hpp"))src->umbrella=true;
    return true;
}

/* A per-header wrapper imports its native header even if the only use is
   inside a macro or conditional. Restore that include in the same branch. */
static const char *tr_native_header(const char *p,size_t n,const char **second){
    const char prefix[]="ellinika_";
    const char *next=memchr(p,'/',n);
    if(next){
        n-=(size_t)(next+1-p);
        p=next+1;
    }
    if(n<=sizeof(prefix)-1 || memcmp(p,prefix,sizeof(prefix)-1))return NULL;
    p+=sizeof(prefix)-1;
    n-=sizeof(prefix)-1;
    if(tr_equal(p,n,"types.h")){*second="stdint.h";return "stddef.h";}
    if(tr_equal(p,n,"diag.h")){*second="errno.h";return "assert.h";}
    for(size_t k=0;k<ENTRY_COUNT;k++)
        if(tr_equal(p,n,ENTRIES[k].header))return ENTRIES[k].header;
    return NULL;
}

static bool tr_continued(const char *s,size_t newline){
    if(newline && s[newline-1]=='\r')newline--;
    return newline && s[newline-1]=='\\';
}

/* The opening quote may be preceded by an encoding prefix, and for C++
   raw strings the closing quote must follow the matching delimiter. */
static size_t tr_quoted(const char *s,size_t n,size_t i,bool cpp){
    size_t q=i;
    if(s[q]=='u' && s[q+1]=='8')q+=2;
    else if(strchr("uUL",s[q]))q++;
    if(cpp && s[q]=='R' && s[q+1]=='"'){
        size_t a=q+2,b=a;
        while(b<n && b-a<=16 && s[b]!='(' && !isspace((unsigned char)s[b]))b++;
        if(b==n || b-a>16 || s[b]!='(')return 0;
        size_t k=b+1;
        while(k<n && n-k>=b-a+2){
            if(s[k]==')' && !memcmp(s+k+1,s+a,b-a) && s[k+1+b-a]=='"')
                return k+2+b-a;
            k++;
        }
        return n;
    }
    if(s[q]!='"' && s[q]!='\'')return 0;
    char quote=s[q++];
    while(q<n){
        if(s[q]==quote)return q+1;
        if(s[q]=='\\' && q+1<n)q++;
        q++;
    }
    return n;
}

/* Comments and continued newlines may separate #, include and the path.
   Keep the original text so comments can survive wrapper removal. */
static size_t tr_skip_space(const char *s,size_t n,size_t i,bool *has_comment){
    while(i<n){
        if(s[i]==' ' || s[i]=='\t' || s[i]=='\v' || s[i]=='\f'){i++;continue;}
        if(s[i]=='/' && s[i+1]=='*'){
            const char *end=strstr(s+i+2,"*/");
            if(!end)break;
            *has_comment=true;
            i=(size_t)(end-s)+2;
            continue;
        }
        if(s[i]=='\\' && s[i+1]=='\n'){i+=2;continue;}
        if(s[i]=='\\' && s[i+1]=='\r' && s[i+2]=='\n'){i+=3;continue;}
        break;
    }
    return i;
}

/* C++ module control lines must be recognized before macro expansion.
   Keep the module name, partitions, header imports and leading export token
   verbatim. Ordinary export declarations remain translatable. */
static void tr_module_lines(struct TrSource *src){
    for(size_t i=0;i<src->count;i++){
        struct TrToken *first=&src->tokens[i];
        if(first->directive || first->kind!=TR_WORD)continue;
        if(i && !src->tokens[i-1].directive && !tr_is(src,i-1,";") && !tr_is(src,i-1,"}"))continue;
        size_t key=i+(tr_is(src,i,"export")?1:0);
        bool module=tr_is(src,key,"module");
        if(!module && !tr_is(src,key,"import"))continue;
        if(key+1>=src->count)continue;
        size_t end=key+1;
        if(module && tr_is(src,end,";") && key==i){
            src->global_fragment=true;
            /* The shim belongs after the global module fragment marker and
               any following ordinary includes, outside conditional code. */
            src->insert=src->len;
            for(size_t k=end+1;k<src->count;k++){
                const struct TrToken *t=&src->tokens[k];
                if(!t->directive || (t->kind==TR_OTHER && src->s[t->start]=='#' &&
                    t->end-t->start>=3 && !memcmp(src->s+t->start,"#if",3))){
                    src->insert=t->start;
                    break;
                }
            }
        }else{
            if(src->tokens[end].kind!=TR_WORD && !tr_is(src,end,":") &&
               !tr_is(src,end,"<") && src->s[src->tokens[end].start]!='"')continue;
            while(end<src->count && !src->tokens[end].directive && !tr_is(src,end,";"))end++;
            if(end>=src->count || !tr_is(src,end,";"))continue;
            if(module)src->module_unit=true;
        }
        for(size_t k=i;k<=end;k++)src->tokens[k].kind=TR_OTHER;
        i=end;
    }
}

static bool tr_lex(struct TrSource *src){
    const char *s=src->s;
    size_t n=src->len;
    src->bom=n>=3 && !memcmp(s,"\xef\xbb\xbf",3)?3:0;
    src->insert=n;
    bool bol=true,directive=false,expression=false;
    for(size_t i=src->bom;i<n;){
        unsigned char ch=(unsigned char)s[i];
        if(isspace(ch)){
            if(ch=='\n' && !tr_continued(s,i)){bol=true;directive=expression=false;}
            i++;
            continue;
        }
        if(ch=='\\' && (s[i+1]=='\n' || (s[i+1]=='\r' && s[i+2]=='\n'))){
            i+=s[i+1]=='\n'?2:3;
            continue;
        }
        if(ch=='/' && s[i+1]=='/'){
            i+=2;
            while(i<n && (s[i]!='\n' || tr_continued(s,i)))i++;
            continue;
        }
        if(ch=='/' && s[i+1]=='*'){
            const char *end=strstr(s+i+2,"*/");
            i=end?(size_t)(end-s)+2:n;
            continue;
        }
        if(bol && ch=='#'){
            bool has_comment=false;
            size_t a=tr_skip_space(s,n,i+1,&has_comment);
            size_t b=a;
            while(b<n && ident_byte((unsigned char)s[b]))b++;
            bol=false;
            directive=true;
            /* Reverse Greek macros inside preprocessing expressions, but
               keep diagnostics, pragmas and include operands as written. */
            expression=tr_equal(s+a,b-a,"define") || tr_equal(s+a,b-a,"undef") ||
                       tr_equal(s+a,b-a,"if") || tr_equal(s+a,b-a,"elif") ||
                       tr_equal(s+a,b-a,"ifdef") || tr_equal(s+a,b-a,"ifndef") ||
                       tr_equal(s+a,b-a,"elifdef") || tr_equal(s+a,b-a,"elifndef");
            bool include=tr_equal(s+a,b-a,"include");
            if(include){
                size_t l=tr_skip_space(s,n,b,&has_comment);
                if(s[l]=='<' || s[l]=='"'){
                    char right=s[l]=='<'?'>':'"';
                    size_t r=l+1;
                    while(r<n && s[r]!=right && s[r]!='\n')r++;
                    if(s[r]==right){
                        bool shim=tr_shim(src,s+l+1,r-l-1);
                        const char *extra=NULL;
                        const char *native=shim?tr_native_header(s+l+1,r-l-1,&extra):NULL;
                        if(native){
                            if(!tr_add(src,l,r+1,TR_WRAPPER,true))return false;
                            src->tokens[src->count-1].replacement=native;
                            src->tokens[src->count-1].second_header=extra;
                        }else if(shim && has_comment){
                            if(!tr_add(src,i,i+1,TR_SHIM,true) ||
                               !tr_add(src,a,b,TR_SHIM,true) ||
                               !tr_add(src,l,r+1,TR_SHIM,true))return false;
                        }else if(shim){
                            if(s[r+1]=='\n')r++;
                            else if(s[r+1]=='\r' && s[r+2]=='\n')r+=2;
                            bol=s[r]=='\n';
                            directive=!bol;
                            if(!tr_add(src,i,r+1,TR_SHIM,true))return false;
                        }else if(!tr_add(src,l+1,r,TR_INCLUDE,true))return false;
                        i=r+1;
                        continue;
                    }
                }
            }
            /* Never place a generated include inside a conditional branch. */
            if(src->insert==n && b-a>=2 && !memcmp(s+a,"if",2))src->insert=i;
            if(!tr_add(src,i,b,TR_OTHER,true))return false;
            i=b;
            continue;
        }
        if(!directive && src->insert==n)src->insert=i;
        bol=false;
        size_t j=tr_quoted(s,n,i,src->cpp);
        enum TrKind kind=TR_OTHER;
        if(j){
            if(src->cpp && j<n && s[j]=='_')
                while(j<n && ident_byte((unsigned char)s[j]))j++;
        }else if(isdigit(ch) || (ch=='.' && isdigit((unsigned char)s[i+1]))){
            j=pp_number_end(s,n,i);
        }else if(ident_byte(ch)){
            j=i+1;
            while(j<n && ident_byte((unsigned char)s[j]))j++;
            if(!directive || expression)kind=TR_WORD;
        }else if(ch==':' && s[i+1]==':'){
            kind=TR_SCOPE;
            j=i+2;
        }else j=i+1;
        if(!tr_add(src,i,j,kind,directive))return false;
        i=j;
    }
    if(src->cpp)tr_module_lines(src);
    /* Preserve indentation, even after a leading multi-line comment. */
    while(src->insert>src->bom && (s[src->insert-1]==' ' || s[src->insert-1]=='\t'))src->insert--;
    return true;
}

static bool tr_namespace(const struct TrSource *src,size_t i){
    return tr_is(src,i,CPP_NAMESPACE) || tr_is(src,i,CPP_NAMESPACE_SHORT);
}

static bool tr_cpp_qualified(const struct TrSource *src,size_t i){
    return i>=2 && src->tokens[i-1].kind==TR_SCOPE &&
                   (tr_is(src,i-2,"std") || tr_namespace(src,i-2));
}

static const struct CppAlias *tr_cpp_alias(const char *p,size_t n,bool greek,bool member){
    for(size_t k=0;k<CPP_ALIAS_COUNT;k++){
        const struct CppAlias *e=&CPP_ALIASES[k];
        if(greek){
            if(tr_equal(p,n,e->name) || tr_equal(p,n,e->short_name))return e;
        }else if(member==(*e->header!=0) && tr_equal(p,n,e->target+(member?5:0)))return e;
    }
    return NULL;
}

/* A nested target such as std::filesystem::path maps to one Greek word.
   Work with tokens so comments and spaces on either side of :: survive. */
static const struct CppAlias *tr_cpp_nested(const struct TrSource *src,size_t i){
    if(i<4 || !tr_cpp_qualified(src,i-2) || src->tokens[i-1].kind!=TR_SCOPE ||
       src->tokens[i-2].kind!=TR_WORD)return NULL;
    const struct TrToken *scope=&src->tokens[i-2];
    for(size_t k=0;k<CPP_ALIAS_COUNT;k++){
        const struct CppAlias *e=&CPP_ALIASES[k];
        if(!*e->header)continue;
        const char *path=e->target+5,*sep=strstr(path,"::");
        if(sep && (size_t)(sep-path)==scope->end-scope->start &&
           !memcmp(src->s+scope->start,path,(size_t)(sep-path)) &&
           tr_is(src,i,sep+2))return e;
    }
    return NULL;
}

static size_t tr_literal_use(const struct TrSource *src,const struct TrToken *t,FILE *out,
                             struct LiteralUse *uses,size_t line){
    if((unsigned char)src->s[t->start]<128)return 0;
    size_t limit=src->len;
    if(t->directive){
        /* A macro body ends at its logical newline, even if a parenthesis
           in the next statement looks like a literal argument. */
        for(size_t i=t->end;i<limit;i++){
            if(src->s[i]=='\n' && !tr_continued(src->s,i)){limit=i;break;}
        }
    }
    return literal_call(src->s,limit,t->start,t->end,out,uses,line,src->cpp);
}

static size_t tr_literal(const struct TrSource *src,const struct TrToken *t,FILE *out){
    return tr_literal_use(src,t,out,NULL,0);
}

static bool tr_detect(const struct TrSource *src){
    if(src->greek)return true;
    for(size_t i=0;i<src->count;i++){
        const struct TrToken *t=&src->tokens[i];
        const char *p=src->s+t->start;
        size_t n=t->end-t->start;
        /* Some compatibility aliases start with Latin letters (e.g. bits_…). */
        if(t->kind!=TR_WORD || !token_has_nonascii(p,n))continue;
        if(tr_literal(src,t,NULL))return true;
        if(src->cpp){
            if(tr_namespace(src,i) || tr_cpp_alias(p,n,true,false))return true;
        }else if(find_greek_alias_token(p,n))return true;
    }
    return false;
}

struct TrHeaders {
    const char *names[ELLINIKA_HEADER_COUNT + CPP_ALIAS_COUNT];
    size_t count;
};

static bool tr_includes(const struct TrSource *src,const char *name){
    for(size_t i=0;i<src->count;i++){
        const struct TrToken *t=&src->tokens[i];
        if(t->kind==TR_INCLUDE && tr_is(src,i,name))return true;
        if(t->kind==TR_WRAPPER && (!strcmp(t->replacement,name) ||
           (t->second_header && !strcmp(t->second_header,name))))return true;
    }
    return false;
}

static void tr_need(const struct TrSource *src,struct TrHeaders *headers,const char *name){
    if(!name || !*name)return;
    for(size_t j=0;j<headers->count;j++)if(!strcmp(headers->names[j],name))return;
    if(!tr_includes(src,name))headers->names[headers->count++]=name;
}

static size_t tr_member_object(const struct TrSource *src,size_t i){
    if(!tr_is(src,i+1,"("))return src->count;
    if(i>=2 && tr_is(src,i-1,"."))return i-2;
    if(i>=3 && tr_is(src,i-2,"-") && tr_is(src,i-1,">") &&
       src->tokens[i-2].end==src->tokens[i-1].start)return i-3;
    return src->count;
}

/* Restrict automatic method renaming to named receivers. A token scanner
   cannot infer types or decide whether a user class also defines size(). */
static bool tr_receiver(const struct TrSource *src,size_t i){
    if(!src->receivers)return false;
    size_t r=tr_member_object(src,i);
    if(r==src->count)return false;
    if(src->tokens[r].kind!=TR_WORD)return false;
    if(r && (tr_is(src,r-1,".") || tr_is(src,r-1,"::") ||
             (r>=2 && tr_is(src,r-2,"-") && tr_is(src,r-1,">"))))return false;
    const char *p=src->receivers;
    while(*p){
        size_t n=strcspn(p,",");
        const struct TrToken *obj=&src->tokens[r];
        if(obj->end-obj->start==n && !memcmp(src->s+obj->start,p,n))return true;
        p+=n;
        if(*p)p++;
    }
    return false;
}

static const struct CppMethod *tr_lookup_method(const struct TrSource *src,size_t i,bool english){
    for(size_t j=0;j<CPP_METHOD_COUNT;j++){
        const struct CppMethod *m=&CPP_METHODS[j];
        if(tr_is(src,i,m->name) || tr_is(src,i,m->short_name) ||
           (english && tr_is(src,i,m->target)))return m;
    }
    return NULL;
}

static bool tr_method(struct TrSource *src,size_t i,bool to_greek,bool compact){
    bool selected=tr_receiver(src,i);
    if(!selected && (!src->method_header || i<src->method_start))return false;
    const struct CppMethod *m=tr_lookup_method(src,i,selected && to_greek);
    if(!m)return false;
    src->tokens[i].replacement=to_greek?(compact?m->short_name:m->name):m->target;
    src->method_used=true;
    return true;
}

/* A Greek member macro already expands to std::name. The namespace bridge
   accepts both qualified and bare spellings. Emit exactly one std:: on return. */
static void tr_cpp_word(struct TrSource *src,size_t i,bool to_greek,bool compact,struct TrHeaders *h){
    struct TrToken *t=&src->tokens[i];
    if(tr_method(src,i,to_greek,compact))return;
    bool qualified=tr_cpp_qualified(src,i);
    if(tr_namespace(src,i)){
        t->replacement=to_greek?(compact?CPP_NAMESPACE_SHORT:CPP_NAMESPACE):"std";
        return;
    }
    const char *p=src->s+t->start;
    size_t n=t->end-t->start;
    bool greek=token_has_nonascii(p,n);
    if(!to_greek && !greek)return;
    const struct CppAlias *e=tr_cpp_alias(p,n,greek,qualified);
    if(!e && to_greek && !greek && (e=tr_cpp_nested(src,i))){
        src->tokens[i-4].replacement=compact?CPP_NAMESPACE_SHORT:CPP_NAMESPACE;
        src->tokens[i-2].replacement="";
        src->tokens[i-1].replacement="";
    }
    if(!e)return;
    if(to_greek){
        if(qualified)src->tokens[i-2].replacement=compact?CPP_NAMESPACE_SHORT:CPP_NAMESPACE;
        t->replacement=compact && *e->short_name?e->short_name:e->name;
    }else{
        t->replacement=qualified && *e->header?e->target+5:e->target;
        /* libstdc++ 14 exposes the C++23 numeric algorithm in <algorithm>. */
        if(*e->extra_include)tr_need(src,h,e->extra_include);
        /* Preserve the source's choice of overload header. For example,
           std::get on a variant has no dependency on <tuple>. Only trust
           explicit includes here, not guesses made for earlier tokens. */
        for(size_t j=0;e->other_headers[j];j++)
            if(tr_includes(src,e->other_headers[j]))return;
        tr_need(src,h,e->header);
    }
}

static void tr_c_word(struct TrSource *src,size_t i,bool to_greek,bool compact,struct TrHeaders *h){
    struct TrToken *t=&src->tokens[i];
    const char *p=src->s+t->start;
    size_t n=t->end-t->start;
    if(to_greek){
        if(token_has_nonascii(p,n)){
            const struct Entry *alias=find_greek_alias_token(p,n);
            if(alias)t->replacement=compact && *alias->short_name?alias->short_name:alias->greek;
            return;
        }
        const struct Entry *e=find_c_symbol_token(p,n);
        /* Preserve punctuation, member names and alternate operator words
           that can be ordinary identifiers without <iso646.h>. */
        if(!e || !e->aliasable || !ident_byte((unsigned char)e->c[0]))return;
        if((i && tr_is(src,i-1,".")) ||
           (i>=2 && tr_is(src,i-1,">") && tr_is(src,i-2,"-")))return;
        if(!tr_equal(p,n,e->c) && (tr_is(src,i,"noreturn") || tr_is(src,i,"imaginary")))return;
        t->replacement=compact && *e->short_name?e->short_name:e->greek;
    }else{
        const struct Entry *e=token_has_nonascii(p,n)?find_greek_alias_token(p,n):NULL;
        if(e)t->replacement=e->c;
        /* Forward translations already have all their original includes.
           Handwritten Greek files can rely on imports from a wrapper. */
        if(!src->vocabulary && src->greek){
            if(!e && (unsigned char)*p<128)e=find_c_symbol_token(p,n);
            if(e)tr_need(src,h,e->header);
        }
    }
}

static bool tr_write(struct TrSource *src,FILE *out,bool to_greek,bool compact){
    struct TrHeaders h={{0},0};
    const char *s=src->s;
    for(size_t i=0;i<src->count;i++){
        struct TrToken *t=&src->tokens[i];
        if(t->kind==TR_SHIM && !to_greek)t->replacement="";
        if(t->kind!=TR_WORD || (to_greek && t->directive))continue;
        size_t end=tr_literal(src,t,NULL);
        if(end){
            if(!to_greek)t->kind=TR_LITERAL;
            else{
                /* Only rename the helper. Preserve the digits, suffix and
                   spacing in its argument, including a decimal scale. */
                for(size_t j=0;j<LITERAL_COUNT;j++){
                    const struct LiteralAlias *a=&LITERALS[j];
                    if(tr_is(src,i,a->name) || tr_is(src,i,a->short_name)){
                        t->replacement=compact?a->short_name:a->name;
                        break;
                    }
                }
            }
            while(i+1<src->count && src->tokens[i+1].start<end)i++;
            continue;
        }
        if(src->cpp)tr_cpp_word(src,i,to_greek,compact,&h);
        else tr_c_word(src,i,to_greek,compact,&h);
    }
    if(to_greek && src->method_used && !src->method_header)
        tr_need(src,&h,"ellinika-c/ellinika_members.hpp");
    else if(to_greek && !src->umbrella && !src->vocabulary)
        tr_need(src,&h,src->cpp?(src->module_unit?"ellinika-c/ellinika.hpp":"ellinika-c/ελληνικά.hpp"):
                "ellinika-c/ellinika_translate.h");

    const char *newline=strstr(s,"\r\n")?"\r\n":"\n";
    size_t pos=0;
    for(size_t i=0;i<=src->count;i++){
        struct TrToken *t=i<src->count?&src->tokens[i]:NULL;
        if(h.count && (!t || t->start>=src->insert)){
            fwrite(s+pos,1,src->insert-pos,out);
            pos=src->insert;
            if(pos>src->bom && s[pos-1]!='\n')fputs(newline,out);
            if(src->module_unit && !src->global_fragment)fprintf(out,"module;%s",newline);
            for(size_t k=0;k<h.count;k++)fprintf(out,"#include <%s>%s",h.names[k],newline);
            h.count=0;
        }
        if(!t || t->start<pos || (to_greek && t->kind==TR_WRAPPER) ||
           (!t->replacement && t->kind!=TR_LITERAL))continue;
        fwrite(s+pos,1,t->start-pos,out);
        if(t->kind==TR_LITERAL)
            pos=tr_literal(src,t,out);
        else{
            if(t->kind==TR_WRAPPER){
                fprintf(out,"<%s>",t->replacement);
                if(t->second_header)fprintf(out,"%s#include <%s>",newline,t->second_header);
            }else fputs(t->replacement,out);
            pos=t->end;
        }
    }
    fwrite(s+pos,1,src->len-pos,out);
    return !ferror(out);
}

static int tr_run(const char *path,const char *output,int direction,bool compact,const char *receivers){
    bool file=output && strcmp(output,"-");
    if(file && same_file(path,output)){
        fputs("translate: choose a different output file / επίλεξε διαφορετικό αρχείο εξόδου\n",stderr);
        return 2;
    }
    struct TrSource src={0};
    src.cpp=cpp_source(path);
    src.receivers=receivers;
    if(receivers && !src.cpp){
        fputs("--members requires C++ input / Η επιλογή --μέλη απαιτεί C++\n",stderr);
        return 2;
    }
    char *text=read_entire_file(path,&src.len);
    src.s=text;
    int rc=2;
    if(!text || memchr(text,0,src.len)){
        fprintf(stderr,"translate: cannot read source / αδυναμία ανάγνωσης πηγής: %s\n",path);
        goto done;
    }
    if(!tr_lex(&src)){
        fputs("translate: out of memory\n",stderr);
        goto done;
    }
    src.greek=tr_detect(&src);
    FILE *out=file?os_fopen(output,"wb"):stdout;
    if(!out){
        fprintf(stderr,"translate: %s: %s\n",output,strerror(errno));
        goto done;
    }
#if defined(_WIN32)
    /* Input was opened in binary mode. Avoid doubling CR in redirected output. */
    if(!file)_setmode(_fileno(stdout),_O_BINARY);
#endif
    bool ok=tr_write(&src,out,direction?direction>0:!src.greek,compact);
    if((file?fclose(out):fflush(out)) || !ok){
        fputs("translate: write failed / σφάλμα εγγραφής\n",stderr);
        goto done;
    }
    rc=0;
done:
    free(src.tokens);
    free(text);
    return rc;
}

static int tr_help(FILE *f){
    fputs("ellinika-c translate FILE [-o FILE] [--to greek|english] [--short|--full]\n"
          "ellinika-c μετάφρασε ΠΗΓΗ [--έξοδος ΑΡΧΕΙΟ] [--προς el|en] [--σύντομα|--πλήρη]\n"
          "C++: --members=v,p | --μέλη=v,p   v.push_back(1) -> v.πρόσθεσε(1)\n"
          "C / C++  English to Greek by default, Greek input to English.\n"
          "Αυτόματη κατεύθυνση. Για μικτό κώδικα επίλεξε --προς el ή --προς en.\n",f);
    return f==stdout?0:2;
}

static int cmd_translate(int argc,char **argv){
    const char *path=NULL,*out=NULL,*receivers=NULL;
    int direction=0,style=0;
    bool options=true;
    for(int i=2;i<argc;i++){
        const char *a=argv[i];
        if(!options || a[0]!='-'){
            if(path)return tr_help(stderr);
            path=a;
            continue;
        }
        if(!strcmp(a,"--")){options=false;continue;}
        if(!strcmp(a,"--help") || !strcmp(a,"-h"))return tr_help(stdout);
        if(!strcmp(a,"-o") || longopt_is(a,"output","έξοδος")){
            if(out)return tr_help(stderr);
            out=longopt_inline_value(a,"output","έξοδος");
            if(!out && i+1<argc)out=argv[++i];
            if(!out || !*out || (out[0]=='-' && out[1]))return tr_help(stderr);
            continue;
        }
        if(longopt_is(a,"short","σύντομα") || longopt_is(a,"full","πλήρη")){
            if(style || strchr(a,'='))return tr_help(stderr);
            style=longopt_is(a,"short","σύντομα")?1:-1;
            continue;
        }
        if(longopt_is(a,"members","μέλη")){
            if(receivers)return tr_help(stderr);
            receivers=longopt_inline_value(a,"members","μέλη");
            if(!receivers && i+1<argc)receivers=argv[++i];
            if(!receivers || !*receivers)return tr_help(stderr);
            bool start=true;
            for(const unsigned char *p=(const unsigned char *)receivers;*p;p++){
                if(*p==',' && !start){start=true;continue;}
                if(!ident_byte(*p) || (start && isdigit(*p)))return tr_help(stderr);
                start=false;
            }
            if(start)return tr_help(stderr);
            continue;
        }
        if(direction)return tr_help(stderr);
        if(!strcmp(a,"--to-greek"))direction=1;
        else if(!strcmp(a,"--to-english"))direction=-1;
        else if(longopt_is(a,"to","προς")){
            const char *v=longopt_inline_value(a,"to","προς");
            if(!v && i+1<argc)v=argv[++i];
            if(!v)return tr_help(stderr);
            if(normalized_equal(v,"greek") || normalized_equal(v,"el") || normalized_equal(v,"ελληνικά"))direction=1;
            else if(normalized_equal(v,"english") || normalized_equal(v,"en") || normalized_equal(v,"αγγλικά"))direction=-1;
            else return tr_help(stderr);
        }else return tr_help(stderr);
    }
    if(!path || (direction<0 && style))return tr_help(stderr);
    return tr_run(path,out,style?1:direction,style==1,receivers);
}
