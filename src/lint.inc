/* Unicode-aware source linting for Ελληνικά-C.
 *
 * Normalization uses frozen Unicode tables generated into unicode_tables.inc.
 * Mixed-script/confusable checks are intentionally Greek-focused and do not
 * claim full conformance to Unicode UTS #39 confusable skeleton data.
 */

typedef struct {
    uint32_t *v;
    size_t n, cap;
} CpVec;

typedef struct {
    char *raw;
    char *nfc;
    char *skeleton;
    unsigned scripts;
    size_t line, col;
} LintIdentifier;

typedef struct {
    LintIdentifier *v;
    size_t n, cap;
} LintIdentifierVec;

typedef struct {
    const char *path;
    int warnings;
    int errors;
    bool warnings_ok,cpp;
    LintIdentifierVec ids;
} LintContext;

static int utf8_checked(const unsigned char *p,const unsigned char *end,uint32_t *cp,size_t *used){
    if(p>=end)return -1;
    unsigned char c=p[0];
    if(c<0x80){*cp=c;*used=1;return 0;}
    if(c>=0xC2&&c<=0xDF){
        if(p+1>=end||(p[1]&0xC0)!=0x80)return -1;
        *cp=((uint32_t)(c&0x1F)<<6)|(uint32_t)(p[1]&0x3F);*used=2;return 0;
    }
    if(c>=0xE0&&c<=0xEF){
        if(p+2>=end||(p[1]&0xC0)!=0x80||(p[2]&0xC0)!=0x80)return -1;
        if(c==0xE0&&p[1]<0xA0)return -1;
        if(c==0xED&&p[1]>=0xA0)return -1;
        *cp=((uint32_t)(c&0x0F)<<12)|((uint32_t)(p[1]&0x3F)<<6)|(uint32_t)(p[2]&0x3F);*used=3;return 0;
    }
    if(c>=0xF0&&c<=0xF4){
        if(p+3>=end||(p[1]&0xC0)!=0x80||(p[2]&0xC0)!=0x80||(p[3]&0xC0)!=0x80)return -1;
        if(c==0xF0&&p[1]<0x90)return -1;
        if(c==0xF4&&p[1]>=0x90)return -1;
        *cp=((uint32_t)(c&7)<<18)|((uint32_t)(p[1]&0x3F)<<12)|((uint32_t)(p[2]&0x3F)<<6)|(uint32_t)(p[3]&0x3F);*used=4;return 0;
    }
    return -1;
}

static size_t utf8_encode_cp(uint32_t cp,char out[5]){
    if(cp<0x80){out[0]=(char)cp;out[1]=0;return 1;}
    if(cp<0x800){out[0]=(char)(0xC0|(cp>>6));out[1]=(char)(0x80|(cp&0x3F));out[2]=0;return 2;}
    if(cp<0x10000){out[0]=(char)(0xE0|(cp>>12));out[1]=(char)(0x80|((cp>>6)&0x3F));out[2]=(char)(0x80|(cp&0x3F));out[3]=0;return 3;}
    out[0]=(char)(0xF0|(cp>>18));out[1]=(char)(0x80|((cp>>12)&0x3F));out[2]=(char)(0x80|((cp>>6)&0x3F));out[3]=(char)(0x80|(cp&0x3F));out[4]=0;return 4;
}

static int cpvec_push(CpVec *x,uint32_t cp){
    if(x->n==x->cap){size_t nc=x->cap?x->cap*2:32;uint32_t *p=(uint32_t*)realloc(x->v,nc*sizeof(*p));if(!p)return -1;x->v=p;x->cap=nc;}
    x->v[x->n++]=cp;return 0;
}

static const UnicodeDecomp *unicode_decomp_find(uint32_t cp){
    size_t lo=0,hi=UNICODE_DECOMP_COUNT;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(UNICODE_DECOMP[m].cp<cp)lo=m+1;else hi=m;}
    return lo<UNICODE_DECOMP_COUNT&&UNICODE_DECOMP[lo].cp==cp?&UNICODE_DECOMP[lo]:NULL;
}
static unsigned unicode_ccc_value(uint32_t cp){
    size_t lo=0,hi=UNICODE_CCC_COUNT;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(UNICODE_CCC[m].cp<cp)lo=m+1;else hi=m;}
    return lo<UNICODE_CCC_COUNT&&UNICODE_CCC[lo].cp==cp?UNICODE_CCC[lo].ccc:0;
}
static uint32_t unicode_comp_find(uint32_t a,uint32_t b){
    size_t lo=0,hi=UNICODE_COMP_COUNT;
    while(lo<hi){size_t m=lo+(hi-lo)/2;const UnicodeComp *x=&UNICODE_COMP[m];if(x->a<a||(x->a==a&&x->b<b))lo=m+1;else hi=m;}
    return lo<UNICODE_COMP_COUNT&&UNICODE_COMP[lo].a==a&&UNICODE_COMP[lo].b==b?UNICODE_COMP[lo].cp:0;
}
static bool unicode_range_has(const UnicodeRange *r,size_t n,uint32_t cp){
    size_t lo=0,hi=n;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(r[m].hi<cp)lo=m+1;else hi=m;}
    return lo<n&&r[lo].lo<=cp&&cp<=r[lo].hi;
}
static bool unicode_xid_start(uint32_t cp){return unicode_range_has(UNICODE_XID_START,UNICODE_XID_START_COUNT,cp);}
static bool unicode_xid_continue(uint32_t cp){return unicode_range_has(UNICODE_XID_CONTINUE,UNICODE_XID_CONTINUE_COUNT,cp);}

#define HANGUL_SBASE 0xAC00u
#define HANGUL_LBASE 0x1100u
#define HANGUL_VBASE 0x1161u
#define HANGUL_TBASE 0x11A7u
#define HANGUL_LCOUNT 19u
#define HANGUL_VCOUNT 21u
#define HANGUL_TCOUNT 28u
#define HANGUL_NCOUNT (HANGUL_VCOUNT*HANGUL_TCOUNT)
#define HANGUL_SCOUNT (HANGUL_LCOUNT*HANGUL_NCOUNT)

static int unicode_decompose_cp(uint32_t cp,CpVec *out){
    if(cp>=HANGUL_SBASE&&cp<HANGUL_SBASE+HANGUL_SCOUNT){
        uint32_t s=cp-HANGUL_SBASE;
        uint32_t l=HANGUL_LBASE+s/HANGUL_NCOUNT;
        uint32_t v=HANGUL_VBASE+(s%HANGUL_NCOUNT)/HANGUL_TCOUNT;
        uint32_t t=HANGUL_TBASE+s%HANGUL_TCOUNT;
        if(cpvec_push(out,l)||cpvec_push(out,v))return -1;
        if(t!=HANGUL_TBASE&&cpvec_push(out,t))return -1;
        return 0;
    }
    const UnicodeDecomp *d=unicode_decomp_find(cp);
    if(!d)return cpvec_push(out,cp);
    if(unicode_decompose_cp(d->a,out))return -1;
    if(d->b&&unicode_decompose_cp(d->b,out))return -1;
    return 0;
}
static uint32_t unicode_compose_pair(uint32_t a,uint32_t b){
    if(a>=HANGUL_LBASE&&a<HANGUL_LBASE+HANGUL_LCOUNT&&b>=HANGUL_VBASE&&b<HANGUL_VBASE+HANGUL_VCOUNT)
        return HANGUL_SBASE+((a-HANGUL_LBASE)*HANGUL_VCOUNT+(b-HANGUL_VBASE))*HANGUL_TCOUNT;
    if(a>=HANGUL_SBASE&&a<HANGUL_SBASE+HANGUL_SCOUNT&&((a-HANGUL_SBASE)%HANGUL_TCOUNT)==0&&b>HANGUL_TBASE&&b<HANGUL_TBASE+HANGUL_TCOUNT)
        return a+(b-HANGUL_TBASE);
    return unicode_comp_find(a,b);
}

static char *unicode_nfc(const char *s,size_t len){
    CpVec d={0};const unsigned char *p=(const unsigned char*)s,*end=p+len;
    while(p<end){uint32_t cp;size_t n;if(utf8_checked(p,end,&cp,&n)){free(d.v);return NULL;}if(unicode_decompose_cp(cp,&d)){free(d.v);return NULL;}p+=n;}
    /* Canonical ordering: stable insertion by combining class within each segment. */
    for(size_t i=1;i<d.n;i++){
        unsigned c=unicode_ccc_value(d.v[i]);if(!c)continue;
        size_t j=i;
        while(j>0){unsigned prev=unicode_ccc_value(d.v[j-1]);if(!prev||prev<=c)break;uint32_t t=d.v[j];d.v[j]=d.v[j-1];d.v[j-1]=t;j--;}
    }
    CpVec c={0};
    if(d.n){if(cpvec_push(&c,d.v[0])){free(d.v);return NULL;}size_t starter=0;unsigned last_ccc=0;
        for(size_t i=1;i<d.n;i++){
            uint32_t cp=d.v[i];unsigned cls=unicode_ccc_value(cp);uint32_t composed=unicode_compose_pair(c.v[starter],cp);
            if(composed&&(last_ccc<cls||last_ccc==0)){c.v[starter]=composed;continue;}
            if(cpvec_push(&c,cp)){free(d.v);free(c.v);return NULL;}
            if(cls==0){starter=c.n-1;last_ccc=0;}else last_ccc=cls;
        }
    }
    size_t cap=c.n*4+1;char *out=(char*)malloc(cap);if(!out){free(d.v);free(c.v);return NULL;}size_t w=0;
    for(size_t i=0;i<c.n;i++){char b[5];size_t n=utf8_encode_cp(c.v[i],b);memcpy(out+w,b,n);w+=n;}out[w]=0;
    free(d.v);free(c.v);return out;
}

static unsigned lint_script(uint32_t cp){
    /* Common/Inherited characters (digits, underscore, combining marks) are 0.
       The linter intentionally focuses on scripts most relevant to Greek source. */
    if((cp>=0x0370&&cp<=0x03FF)||(cp>=0x1F00&&cp<=0x1FFF))return 1u; /* Greek */
    if((cp>='A'&&cp<='Z')||(cp>='a'&&cp<='z')||(cp>=0x00C0&&cp<=0x024F)||(cp>=0x1E00&&cp<=0x1EFF)||(cp>=0x2C60&&cp<=0x2C7F)||(cp>=0xA720&&cp<=0xA7FF)||(cp>=0xAB30&&cp<=0xAB6F))return 2u; /* Latin */
    if((cp>=0x0400&&cp<=0x052F)||(cp>=0x1C80&&cp<=0x1C8F)||(cp>=0x2DE0&&cp<=0x2DFF)||(cp>=0xA640&&cp<=0xA69F))return 4u; /* Cyrillic */
    return 0;
}
static const char *lint_script_names(unsigned s){
    if(s==1)return "Ελληνικά";
    if(s==2)return "Λατινικά";
    if(s==4)return "Κυριλλικά";
    if(s==3)return "Ελληνικά + Λατινικά";
    if(s==5)return "Ελληνικά + Κυριλλικά";
    if(s==6)return "Λατινικά + Κυριλλικά";
    if(s==7)return "Ελληνικά + Λατινικά + Κυριλλικά";
    return "άλλα/κοινά";
}

static uint32_t lint_confusable_cp(uint32_t cp){
    if(cp>='A'&&cp<='Z')return cp+32;
    switch(cp){
        /* Obvious Greek/Latin lookalikes. Keep this list deliberately conservative. */
        case 0x0391:return 'a'; case 0x0392:return 'b'; case 0x0395:return 'e'; case 0x0396:return 'z';
        case 0x0397:return 'h'; case 0x0399:return 'i'; case 0x039A:return 'k'; case 0x039C:return 'm';
        case 0x039D:return 'n'; case 0x039F:return 'o'; case 0x03A1:return 'p'; case 0x03A4:return 't';
        case 0x03A5:return 'y'; case 0x03A7:return 'x'; case 0x03BF:return 'o'; case 0x03C1:return 'p';
        case 0x03C7:return 'x'; case 0x03B9:return 'i';
        /* Common Cyrillic/Latin lookalikes, useful because accidental Cyrillic paste is a real hazard. */
        case 0x0410:case 0x0430:return 'a'; case 0x0412:return 'b'; case 0x0415:case 0x0435:return 'e';
        case 0x041A:case 0x043A:return 'k'; case 0x041C:return 'm'; case 0x041D:return 'h';
        case 0x041E:case 0x043E:return 'o'; case 0x0420:case 0x0440:return 'p'; case 0x0421:case 0x0441:return 'c';
        case 0x0422:return 't'; case 0x0425:case 0x0445:return 'x'; case 0x0423:case 0x0443:return 'y';
        default:return cp;
    }
}
static char *lint_skeleton(const char *s,size_t len){
    const unsigned char *p=(const unsigned char*)s,*end=p+len;size_t cap=len*4+16,w=0;char *out=(char*)malloc(cap);if(!out)return NULL;
    while(p<end){uint32_t cp;size_t n;if(utf8_checked(p,end,&cp,&n)){free(out);return NULL;}cp=lint_confusable_cp(cp);char b[5];size_t m=utf8_encode_cp(cp,b);if(w+m+1>cap){cap=(cap+m+32)*2;char *q=(char*)realloc(out,cap);if(!q){free(out);return NULL;}out=q;}memcpy(out+w,b,m);w+=m;p+=n;}
    out[w]=0;return out;
}

static void lint_diag(LintContext *ctx,bool error,size_t line,size_t col,const char *code,const char *fmt,...){
    fprintf(stderr,"%s:%zu:%zu: %s %s: ",ctx->path,line,col,error?"error":"warning",code);
    va_list ap;va_start(ap,fmt);vfprintf(stderr,fmt,ap);va_end(ap);fputc('\n',stderr);
    if(error)ctx->errors++;else ctx->warnings++;
}

static bool lint_is_bidi_control(uint32_t cp){return cp==0x061C||cp==0x200E||cp==0x200F||(cp>=0x202A&&cp<=0x202E)||(cp>=0x2066&&cp<=0x2069);}
static bool lint_is_invisible(uint32_t cp){return cp==0x00AD||cp==0x200B||cp==0x200C||cp==0x200D||cp==0x2060||cp==0xFEFF;}
static bool lint_is_odd_space(uint32_t cp){return cp==0x00A0||cp==0x1680||(cp>=0x2000&&cp<=0x200A)||cp==0x2028||cp==0x2029||cp==0x202F||cp==0x205F||cp==0x3000;}

static const char *lint_punctuation_hint(uint32_t cp){
    switch(cp){
        case 0x037E:return "το ελληνικό ερωτηματικό U+037E μοιάζει με ';'· στη C χρησιμοποίησε ASCII ';'";
        case 0x0387:case 0x00B7:return "η άνω τελεία/μεσαία τελεία δεν είναι τελεστής C";
        case 0x2018:case 0x2019:return "έξυπνη απόστροφος· για character literal χρησιμοποίησε ASCII '\\''";
        case 0x201C:case 0x201D:return "έξυπνα εισαγωγικά· για string χρησιμοποίησε ASCII '\"'";
        case 0x2212:return "Unicode minus U+2212· στη C ο τελεστής αφαίρεσης είναι ASCII '-'";
        case 0x00D7:return "σύμβολο πολλαπλασιασμού ×· στη C χρησιμοποίησε '*'";
        case 0x00F7:return "σύμβολο διαίρεσης ÷· στη C χρησιμοποίησε '/'";
        case 0x2260:return "σύμβολο ≠· στη C χρησιμοποίησε '!='";
        case 0x2264:return "σύμβολο ≤· στη C χρησιμοποίησε '<='";
        case 0x2265:return "σύμβολο ≥· στη C χρησιμοποίησε '>='";
        case 0x2190:return "βέλος ←· στη C η ανάθεση γράφεται '='";
        default:return NULL;
    }
}

static unsigned lint_identifier_scripts(const char *s,size_t len){
    unsigned scripts=0;const unsigned char *p=(const unsigned char*)s,*end=p+len;
    while(p<end){uint32_t cp;size_t n;if(utf8_checked(p,end,&cp,&n))break;scripts|=lint_script(cp);p+=n;}return scripts;
}
static int lint_ids_push(LintIdentifierVec *x,const char *raw,const char *nfc,const char *skeleton,unsigned scripts,size_t line,size_t col){
    if(x->n==x->cap){size_t nc=x->cap?x->cap*2:64;LintIdentifier *p=(LintIdentifier*)realloc(x->v,nc*sizeof(*p));if(!p)return -1;x->v=p;x->cap=nc;}
    LintIdentifier *d=&x->v[x->n++];d->raw=xstrdup(raw);d->nfc=xstrdup(nfc);d->skeleton=xstrdup(skeleton);d->scripts=scripts;d->line=line;d->col=col;
    if(!d->raw||!d->nfc||!d->skeleton)return -1;
    return 0;
}
static void lint_ids_free(LintIdentifierVec *x){for(size_t i=0;i<x->n;i++){free(x->v[i].raw);free(x->v[i].nfc);free(x->v[i].skeleton);}free(x->v);memset(x,0,sizeof(*x));}

static int lint_process_identifier(LintContext *ctx,const char *p,size_t len,size_t line,size_t col){
    char *raw=(char*)malloc(len+1);if(!raw)return -1;memcpy(raw,p,len);raw[len]=0;
    char *nfc=unicode_nfc(raw,len);if(!nfc){free(raw);return -1;}
    unsigned scripts=lint_identifier_scripts(raw,len);
    bool official_alias=ctx->cpp
        ? (tr_cpp_alias(raw,len,true,false)!=NULL || !strcmp(raw,CPP_NAMESPACE) || !strcmp(raw,CPP_NAMESPACE_SHORT))
        : find_greek_alias_token(raw,len)!=NULL;
    if(strcmp(raw,nfc))lint_diag(ctx,false,line,col,"ELU002","το identifier «%s» δεν είναι σε Unicode NFC· προτεινόμενη γραφή: «%s»",raw,nfc);
    unsigned major=scripts&7u;
    if(!official_alias&&major&&(major&(major-1)))lint_diag(ctx,false,line,col,"ELU003","το identifier «%s» αναμιγνύει scripts (%s)",raw,lint_script_names(major));
    char *sk=lint_skeleton(nfc,strlen(nfc));if(!sk){free(raw);free(nfc);return -1;}
    bool already=false;
    if(!official_alias){
        for(size_t i=0;i<ctx->ids.n;i++){
            LintIdentifier *old=&ctx->ids.v[i];
            if(!strcmp(raw,old->raw)){already=true;break;}
            if(!strcmp(nfc,old->nfc))
                lint_diag(ctx,false,line,col,"ELU008","το identifier «%s» κανονικοποιείται στο ίδιο NFC με «%s» (πρώτη εμφάνιση %zu:%zu)",raw,old->raw,old->line,old->col);
            if(strcmp(raw,old->raw)&&!strcmp(sk,old->skeleton)&&major&&old->scripts&&(major!=old->scripts))
                lint_diag(ctx,false,line,col,"ELU004","το identifier «%s» είναι οπτικά συγχύσιμο με «%s» (πρώτη εμφάνιση %zu:%zu)",raw,old->raw,old->line,old->col);
        }
        if(!already&&lint_ids_push(&ctx->ids,raw,nfc,sk,major,line,col)){free(raw);free(nfc);free(sk);return -1;}
    }
    free(raw);free(nfc);free(sk);return 0;
}

static int lint_validate_and_controls(LintContext *ctx,const char *src,size_t len){
    const unsigned char *base=(const unsigned char*)src,*p=base,*end=base+len;size_t line=1,col=1;
    while(p<end){
        size_t off=(size_t)(p-base);uint32_t cp;size_t n;
        if(utf8_checked(p,end,&cp,&n)){
            lint_diag(ctx,true,line,col,"ELU001","μη έγκυρη ακολουθία UTF-8 κοντά στο byte %zu",off);return -1;
        }
        if(cp==0xFEFF&&off==0){p+=n;col++;continue;}
        if(lint_is_bidi_control(cp))lint_diag(ctx,true,line,col,"ELU005","βρέθηκε Unicode bidi control U+%04X· μπορεί να αλλάξει οπτικά τη σειρά του source",cp);
        else if(lint_is_invisible(cp))lint_diag(ctx,false,line,col,"ELU006","βρέθηκε αόρατος/format χαρακτήρας U+%04X",cp);
        else if(lint_is_odd_space(cp))lint_diag(ctx,false,line,col,"ELU007","βρέθηκε μη συνηθισμένο Unicode whitespace U+%04X",cp);
        if(cp=='\n'){line++;col=1;}else col++;
        p+=n;
    }
    return 0;
}

enum LintLexState { LL_NORMAL, LL_LINE_COMMENT, LL_BLOCK_COMMENT, LL_STRING, LL_CHAR };
static int lint_identifiers_and_punctuation(LintContext *ctx,const char *src,size_t len){
    const unsigned char *base=(const unsigned char*)src,*p=base,*end=base+len;size_t line=1,col=1;enum LintLexState st=LL_NORMAL;
    if((size_t)(end-p)>=3&&p[0]==0xEF&&p[1]==0xBB&&p[2]==0xBF){p+=3;col++;}
    while(p<end){
        uint32_t cp;size_t n;if(utf8_checked(p,end,&cp,&n))return -1;
        if(st==LL_NORMAL){
            if(cp=='/'&&p+1<end&&p[1]=='/'){p+=2;col+=2;st=LL_LINE_COMMENT;continue;}
            if(cp=='/'&&p+1<end&&p[1]=='*'){p+=2;col+=2;st=LL_BLOCK_COMMENT;continue;}
            /* The Unicode safety pass still checks controls inside literals.
               Here, skip raw strings including embedded quotes and newlines. */
            if(ctx->cpp && cp<128 && strchr("uULR\"'",(int)cp)){
                size_t after=tr_quoted(src,len,(size_t)(p-base),true);
                if(after){
                    while(p<base+after){
                        unsigned char ch=*p++;
                        if(ch=='\n'){line++;col=1;}
                        else if((ch&0xc0)!=0x80)col++;
                    }
                    continue;
                }
            }
            if(cp=='"'){p+=n;col++;st=LL_STRING;continue;}
            if(cp>='0' && cp<='9'){
                size_t bytes=pp_number_end((const char*)p,(size_t)(end-p),0);
                p+=bytes;col+=bytes;continue;
            }
            if(cp=='\''){p+=n;col++;st=LL_CHAR;continue;}
            const char *hint=lint_punctuation_hint(cp);if(hint)lint_diag(ctx,false,line,col,"ELU009","%s",hint);
            bool start=(cp=='_')||(cp<128&&(isalpha((unsigned char)cp)))||(cp>=128&&unicode_xid_start(cp));
            if(start){
                const unsigned char *q=p+n;size_t token_cols=1;
                while(q<end){uint32_t c2;size_t n2;if(utf8_checked(q,end,&c2,&n2))break;bool cont=(c2=='_')||(c2<128&&isalnum((unsigned char)c2))||(c2>=128&&unicode_xid_continue(c2));if(!cont)break;q+=n2;token_cols++;}
                if(lint_process_identifier(ctx,(const char*)p,(size_t)(q-p),line,col))return -1;
                p=q;col+=token_cols;continue;
            }
            p+=n;if(cp=='\n'){line++;col=1;}else col++;continue;
        }
        if(st==LL_LINE_COMMENT){
            if(cp=='\n'){
                if(!tr_continued(src,(size_t)(p-base)))st=LL_NORMAL;
                line++;col=1;
            }else col++;
            p+=n;continue;
        }
        if(st==LL_BLOCK_COMMENT){
            if(cp=='*'&&p+1<end&&p[1]=='/'){p+=2;col+=2;st=LL_NORMAL;continue;}
            p+=n;if(cp=='\n'){line++;col=1;}else col++;continue;
        }
        if(st==LL_STRING||st==LL_CHAR){
            p+=n;
            if(cp=='\\'&&p<end){uint32_t esc;size_t en;if(!utf8_checked(p,end,&esc,&en)){p+=en;if(esc=='\n'){line++;col=1;}else col++;}continue;}
            if(cp=='\n'){line++;col=1;}else col++;
            if((st==LL_STRING&&cp=='"')||(st==LL_CHAR&&cp=='\''))st=LL_NORMAL;
            continue;
        }
    }
    return 0;
}

static void lint_print_rules(void){
    puts("Ελληνικά-C Unicode lint rules\n");
    puts("  ELU001 error   Μη έγκυρο UTF-8.");
    puts("  ELU002 warning Identifier που δεν είναι σε NFC (με προτεινόμενη NFC γραφή).");
    puts("  ELU003 warning Ανάμιξη Ελληνικών/Λατινικών/Κυριλλικών στο ίδιο identifier.");
    puts("  ELU004 warning Οπτικά συγχύσιμα identifiers μεταξύ διαφορετικών scripts (Greek-focused subset).");
    puts("  ELU005 error   Unicode bidi control στο source.");
    puts("  ELU006 warning Αόρατος ή format χαρακτήρας, π.χ. zero-width space/joiner.");
    puts("  ELU007 warning Ασυνήθιστο Unicode whitespace, π.χ. NBSP.");
    puts("  ELU008 warning Δύο διαφορετικές raw γραφές που καταλήγουν στο ίδιο NFC identifier.");
    puts("  ELU009 warning Unicode punctuation που μοιάζει με C syntax (π.χ. ;, −, ≠, smart quotes).\n");
    printf("Normalization tables: Unicode %s\n",ELLINIKA_UNICODE_DATA_VERSION);
    puts("Η NFC λογική είναι γενική Unicode. Το mixed-script/confusable μέρος είναι σκόπιμα συντηρητικό και Greek-focused· δεν ισχυρίζεται πλήρη UTS #39 confusable conformance.");
}

static int cmd_lint_source(const char *path,bool warnings_ok){
    size_t len=0;char *src=read_entire_file(path,&len);if(!src){fprintf(stderr,"lint: δεν διαβάζεται: %s\n",path);return 2;}
    LintContext ctx={0};ctx.path=path;ctx.warnings_ok=warnings_ok;ctx.cpp=cpp_source(path);
    int valid=lint_validate_and_controls(&ctx,src,len);
    if(valid==0&&lint_identifiers_and_punctuation(&ctx,src,len)<0){fprintf(stderr,"lint: εσωτερικό σφάλμα κατά την ανάλυση Unicode\n");free(src);lint_ids_free(&ctx.ids);return 2;}
    printf("lint %s: %d error(s), %d warning(s) [Unicode %s]\n",path,ctx.errors,ctx.warnings,ELLINIKA_UNICODE_DATA_VERSION);
    if(ctx.errors==0&&ctx.warnings==0)puts("OK: δεν βρέθηκαν Unicode/source-readability προβλήματα.");
    free(src);lint_ids_free(&ctx.ids);
    fflush(stderr);
    if(ctx.errors)return 1;
    if(ctx.warnings&&!warnings_ok)return 1;
    return 0;
}
