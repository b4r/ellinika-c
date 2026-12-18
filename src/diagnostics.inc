/* Compiler diagnostic teaching layer.
 *
 * The host compiler remains authoritative. We replay the exact bytes emitted on
 * stderr during this invocation, then optionally append Greek teaching context.
 * Matching is deliberately best-effort and does not alter compiler exit status.
 */

static bool diag_contains_ci(const char *hay,const char *needle){
    if(!hay||!needle||!*needle)return false;
    size_t n=strlen(needle);
    for(const char *p=hay;*p;p++){
        size_t i=0;
        while(i<n && p[i] && tolower((unsigned char)p[i])==tolower((unsigned char)needle[i]))i++;
        if(i==n)return true;
    }
    return false;
}

static bool diag_rule_matches(const struct DiagnosticRule *r,const char *text){
    const char *p=r->patterns;
    while(p&&*p){
        const char *end=strchr(p,'\n');
        size_t n=end?(size_t)(end-p):strlen(p);
        if(n){
            char pat[512];
            if(n>=sizeof(pat))n=sizeof(pat)-1;
            memcpy(pat,p,n);pat[n]='\0';
            if(diag_contains_ci(text,pat))return true;
        }
        if(!end)break;
        p=end+1;
    }
    return false;
}

static void diag_print_multiline_bullets(FILE *f,const char *text,const char *prefix){
    const char *p=text;
    while(p&&*p){
        const char *end=strchr(p,'\n');
        size_t n=end?(size_t)(end-p):strlen(p);
        if(n){fprintf(f,"%s%.*s\n",prefix,(int)n,p);}
        if(!end)break;
        p=end+1;
    }
}

static int diag_print_help(FILE *f,const char *text,bool no_match_message){
    int matched=0;
    for(size_t i=0;i<DIAGNOSTIC_RULE_COUNT;i++){
        const struct DiagnosticRule *r=&DIAGNOSTIC_RULES[i];
        if(!diag_rule_matches(r,text))continue;
        if(!matched){
            fprintf(f,"\nΕλληνικά-C — ελληνική επεξήγηση compiler diagnostics\n");
            fprintf(f,"  Το πραγματικό compiler output παραπάνω αναπαράχθηκε αυτούσιο.\n");
            fprintf(f,"  Η παρακάτω ενότητα είναι teaching context και δεν αλλάζει το exit status.\n\n");
        }
        fprintf(f,"  %s — %s\n",r->id,r->title_el);
        fprintf(f,"    %s\n",r->explanation_el);
        if(r->hints[0]){
            fprintf(f,"    Τι να ελέγξεις:\n");
            diag_print_multiline_bullets(f,r->hints,"      - ");
        }
        if(r->related[0]){
            fprintf(f,"    Σχετικά: ");
            const char *p=r->related;bool first=true;
            while(*p){
                const char *end=strchr(p,'\n');size_t n=end?(size_t)(end-p):strlen(p);
                if(n){fprintf(f,"%s%.*s",first?"":", ",(int)n,p);first=false;}
                if(!end)break;
                p=end+1;
            }
            fprintf(f,"\n");
        }
        fprintf(f,"\n");
        matched++;
    }
    if(!matched&&no_match_message){
        fprintf(f,"Δεν αναγνωρίστηκε γνωστό diagnostic pattern. Το compiler log δεν αλλάχθηκε.\n");
    }
    return matched;
}

static void diag_print_rules(FILE *f){
    fprintf(f,"Ελληνικά-C compiler diagnostic teaching rules (%zu)\n",(size_t)DIAGNOSTIC_RULE_COUNT);
    fprintf(f,"Το πραγματικό compiler diagnostic παραμένει authoritative.\n\n");
    for(size_t i=0;i<DIAGNOSTIC_RULE_COUNT;i++){
        const struct DiagnosticRule *r=&DIAGNOSTIC_RULES[i];
        fprintf(f,"%s — %s\n  %s\n",r->id,r->title_el,r->explanation_el);
        if(r->hints[0])diag_print_multiline_bullets(f,r->hints,"  - ");
        fputc('\n',f);
    }
}

static int cmd_diagnostics(const char *arg){
    if(!arg||!strcmp(arg,"--rules")||!strcmp(arg,"rules")){
        diag_print_rules(stdout);return 0;
    }
    size_t n=0;char *text=read_entire_file(arg,&n);
    if(!text){fprintf(stderr,"diagnostics: δεν διαβάζεται: %s\n",arg);return 2;}
    (void)n;
    int matched=diag_print_help(stdout,text,true);
    free(text);
    return matched?0:1;
}

/* Capture stderr from one compiler invocation, replay its bytes unchanged, and
 * return a copy for best-effort teaching analysis. The redirection can change
 * tty-sensitive decoration (for example automatic color), but we do not rewrite
 * any byte the compiler emits into the captured stream. */
static int wait_exec_capture_stderr(char *const argv[],char **captured,size_t *captured_size){
    if(captured)*captured=NULL;
    if(captured_size)*captured_size=0;
    FILE *tmp=tmpfile();
    if(!tmp)return wait_exec(argv);
    fflush(stderr);
#if defined(_WIN32)
    int errfd=_fileno(stderr),tmpfd=_fileno(tmp);
    int saved=_dup(errfd);
    if(saved<0||_dup2(tmpfd,errfd)!=0){if(saved>=0)_close(saved);fclose(tmp);return wait_exec(argv);}
#else
    int errfd=fileno(stderr),tmpfd=fileno(tmp);
    int saved=dup(errfd);
    if(saved<0||dup2(tmpfd,errfd)<0){if(saved>=0)close(saved);fclose(tmp);return wait_exec(argv);}
#endif
    int rc=wait_exec(argv);
    fflush(stderr);
#if defined(_WIN32)
    _dup2(saved,errfd);_close(saved);
#else
    dup2(saved,errfd);close(saved);
#endif
    if(fseek(tmp,0,SEEK_END)){fclose(tmp);return rc;}
    long ln=ftell(tmp);if(ln<0){fclose(tmp);return rc;}
    if(fseek(tmp,0,SEEK_SET)){fclose(tmp);return rc;}
    size_t n=(size_t)ln;
    char *buf=(char*)malloc(n+1);
    if(!buf){
        char chunk[4096];size_t got;
        while((got=fread(chunk,1,sizeof(chunk),tmp))>0)fwrite(chunk,1,got,stderr);
        fclose(tmp);fflush(stderr);return rc;
    }
    size_t got=fread(buf,1,n,tmp);fclose(tmp);buf[got]='\0';
    if(got)fwrite(buf,1,got,stderr);
    fflush(stderr);
    if(captured)*captured=buf;else free(buf);
    if(captured_size)*captured_size=got;
    return rc;
}

static bool diag_c_keyword_token(const char *p,size_t n){
    static const char *kw[]={"auto","break","case","char","const","continue","default","do","double","else","enum","extern","float","for","goto","if","inline","int","long","register","restrict","return","short","signed","sizeof","static","struct","switch","typedef","union","unsigned","void","volatile","while","_Alignas","_Alignof","_Atomic","_Bool","_Complex","_Generic","_Imaginary","_Noreturn","_Static_assert","_Thread_local","alignas","alignof","bool","constexpr","false","nullptr","static_assert","thread_local","true","typeof","typeof_unqual"};
    for(size_t i=0;i<sizeof(kw)/sizeof(kw[0]);i++) {
        if(strlen(kw[i])==n&&!memcmp(kw[i],p,n)) return true;
    }
    return false;
}
static int diag_hexval(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;}
static void diag_decode_ucn_inplace(char *s,size_t cap){
    char out[512];size_t r=0,w=0,n=strlen(s);while(r<n&&w+1<sizeof(out)){if(s[r]=='\\'&&r+2<n&&(s[r+1]=='u'||s[r+1]=='U')){int digits=s[r+1]=='u'?4:8;if(r+2+(size_t)digits<=n){uint32_t cp=0;bool ok=true;for(int i=0;i<digits;i++){int h=diag_hexval(s[r+2+i]);if(h<0){ok=false;break;}cp=(cp<<4)|(uint32_t)h;}if(ok){char b[5];size_t m=utf8_encode_cp(cp,b);if(w+m<sizeof(out)){memcpy(out+w,b,m);w+=m;r+=2+(size_t)digits;continue;}}}}out[w++]=s[r++];}out[w]='\0';if(cap){size_t copy=w<cap-1?w:cap-1;memcpy(s,out,copy);s[copy]='\0';}
}
static bool diag_extract_quoted(const char *line,char *out,size_t cap){
    const char *a=strchr(line,'\'');if(a){const char *b=strchr(a+1,'\'');if(b&&b>a+1){size_t n=(size_t)(b-a-1);if(n>=cap)n=cap-1;memcpy(out,a+1,n);out[n]='\0';diag_decode_ucn_inplace(out,cap);return true;}}
    const char *lq="\xE2\x80\x98",*rq="\xE2\x80\x99";a=strstr(line,lq);if(a){a+=3;const char *b=strstr(a,rq);if(b&&b>a){size_t n=(size_t)(b-a);if(n>=cap)n=cap-1;memcpy(out,a,n);out[n]='\0';diag_decode_ucn_inplace(out,cap);return true;}}
    return false;
}
static bool diag_extract_undeclared_identifier(const char *text,char *out,size_t cap){
    const char *p=text;while(p&&*p){const char *end=strchr(p,'\n');size_t n=end?(size_t)(end-p):strlen(p);char line[4096];if(n>=sizeof(line))n=sizeof(line)-1;memcpy(line,p,n);line[n]='\0';if((diag_contains_ci(line,"undeclared")||diag_contains_ci(line,"not declared"))&&diag_extract_quoted(line,out,cap))return true;if(!end)break;p=end+1;}return false;
}
struct DiagIdHit{int d;char name[256];size_t line;};
static void diag_id_hit_add(struct DiagIdHit hits[3],const char *name,size_t n,size_t line,int d){
    for(int k=0;k<3;k++)if(d<hits[k].d){for(int q=2;q>k;q--)hits[q]=hits[q-1];hits[k].d=d;hits[k].line=line;if(n>=sizeof(hits[k].name))n=sizeof(hits[k].name)-1;memcpy(hits[k].name,name,n);hits[k].name[n]='\0';break;}
}
static int diag_source_identifier_hits(const char *path,const char *typo,struct DiagIdHit hits[3]){
    for(int k=0;k<3;k++){hits[k].d=999;hits[k].name[0]='\0';hits[k].line=0;}size_t len=0;char *src=read_entire_file(path,&len);if(!src)return 0;enum LexState st=LEX_NORMAL;size_t line=1;
    for(size_t i=0;i<len;){unsigned char c=(unsigned char)src[i];if(st==LEX_NORMAL){if(c=='/'&&i+1<len&&src[i+1]=='/'){i+=2;st=LEX_LINE_COMMENT;continue;}if(c=='/'&&i+1<len&&src[i+1]=='*'){i+=2;st=LEX_BLOCK_COMMENT;continue;}if(c=='"'){i++;st=LEX_STRING;continue;}if(c=='\''){i++;st=LEX_CHAR;continue;}if(ident_byte(c)&&!(c>='0'&&c<='9')){size_t j=i+1;while(j<len&&ident_byte((unsigned char)src[j]))j++;size_t n=j-i;if(!(strlen(typo)==n&&!memcmp(src+i,typo,n))&&!diag_c_keyword_token(src+i,n)&&!find_greek_alias_token(src+i,n)&&!find_c_symbol_token(src+i,n)){char cand[256];size_t m=n;if(m>=sizeof(cand))m=sizeof(cand)-1;memcpy(cand,src+i,m);cand[m]='\0';int d=fuzzy_distance(typo,cand);if(d<=fuzzy_threshold(typo)+1)diag_id_hit_add(hits,cand,m,line,d);}i=j;continue;}if(c=='\n')line++;i++;continue;}if(st==LEX_LINE_COMMENT){if(c=='\n'){line++;st=LEX_NORMAL;}i++;continue;}if(st==LEX_BLOCK_COMMENT){if(c=='*'&&i+1<len&&src[i+1]=='/'){i+=2;st=LEX_NORMAL;continue;}if(c=='\n')line++;i++;continue;}if(st==LEX_STRING||st==LEX_CHAR){i++;if(c=='\\'&&i<len){if(src[i]=='\n')line++;i++;continue;}if(c=='\n')line++;if((st==LEX_STRING&&c=='"')||(st==LEX_CHAR&&c=='\''))st=LEX_NORMAL;continue;}}
    free(src);int n=0;for(int k=0;k<3;k++)if(hits[k].d<999)n++;return n;
}
static int diag_reference_hits(const char *typo,size_t idx[3],int dist[3]){for(int k=0;k<3;k++){idx[k]=0;dist[k]=999;}for(size_t i=0;i<ENTRY_COUNT;i++){if(!ENTRIES[i].aliasable)continue;int a=fuzzy_distance(typo,ENTRIES[i].greek),b=fuzzy_distance(typo,ENTRIES[i].c),d=a<b?a:b;for(int k=0;k<3;k++)if(d<dist[k]){for(int q=2;q>k;q--){dist[q]=dist[q-1];idx[q]=idx[q-1];}dist[k]=d;idx[k]=i;break;}}int n=0,max=fuzzy_threshold(typo)+1;for(int k=0;k<3;k++)if(dist[k]<=max)n++;return n;}
static void diag_print_identifier_suggestions(FILE *f,const char *text,const char *source_path){
    if(!source_path||!text) return;
    char typo[256];
    if(!diag_extract_undeclared_identifier(text,typo,sizeof(typo))) return;
    struct DiagIdHit local[3];
    int ln=diag_source_identifier_hits(source_path,typo,local);
    size_t ridx[3]; int rdist[3];
    int rn=diag_reference_hits(typo,ridx,rdist);
    if(!ln&&!rn) return;
    fprintf(f,"  ELS001 — Πιθανό ορθογραφικό λάθος identifier\n    Ο compiler ανέφερε το `%s` ως μη δηλωμένο.\n",typo);
    if(ln){fprintf(f,"    Παρόμοια identifiers στο ίδιο source:\n");for(int k=0;k<3&&local[k].d<999;k++)fprintf(f,"      - %s  (γραμμή %zu)\n",local[k].name,local[k].line);}
    if(rn){fprintf(f,"    Παρόμοιοι όροι Ελληνικά-C / C reference:\n");int max=fuzzy_threshold(typo)+1;for(int k=0;k<3&&rdist[k]<=max;k++){const struct Entry *e=&ENTRIES[ridx[k]];fprintf(f,"      - %s -> %s\n",e->greek,e->c);}}
    fprintf(f,"    Η πρόταση δεν αλλάζει ούτε εκτελεί αυτόματα το source.\n\n");
}

static int wait_exec_with_diagnostic_help(char *const argv[],bool raw,const char *source_path){
    if(raw)return wait_exec(argv);
    char *text=NULL;size_t n=0;
    int rc=wait_exec_capture_stderr(argv,&text,&n);
    if(text&&n){diag_print_help(stderr,text,false);diag_print_identifier_suggestions(stderr,text,source_path);}
    free(text);
    return rc;
}
