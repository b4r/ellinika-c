/* Ελληνικά-C: self-contained Greek vocabulary/documentation/compiler helper. */
#if defined(__APPLE__)
/* The Darwin SDK exposes mkdtemp in <unistd.h> with its full API enabled. */
#ifndef _DARWIN_C_SOURCE
#define _DARWIN_C_SOURCE 1
#endif
#elif !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#if defined(_WIN32)
#define strcasecmp _stricmp
#endif

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <process.h>
#include <wchar.h>
#ifndef PATH_MAX
#define PATH_MAX 32768
#endif
#else
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <dirent.h>
#include <strings.h>
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#endif

struct Entry {
    const char *id, *greek, *short_name, *legacy_greek, *c, *c_aliases, *category, *kind;
    const char *summary_el, *summary_en, *header, *standard;
    const char *syntax, *notes_el, *returns_el, *params_text, *example;
    const char *warning_el, *portability_el, *search_norm, *manual_text;
    int aliasable;
};
struct Category { const char *key, *label; };
struct HeaderAudit { const char *header; int covered, total; const char *missing; };
struct ConditionalAudit { const char *header, *label; int covered, total; const char *missing; };
struct DiagnosticRule { const char *id, *title_el, *explanation_el, *patterns, *hints, *related; };
struct Resource { const char *path; const char *data; size_t size; };

#include "unicode_tables.inc"
#include "generated.inc"

#if defined(_WIN32)
static wchar_t *utf8_to_wide(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, NULL, 0);
    if (n <= 0) return NULL;
    wchar_t *w = (wchar_t *)malloc((size_t)n * sizeof(*w));
    if (!w) return NULL;
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, w, n)) {
        free(w); return NULL;
    }
    return w;
}
static char *wide_to_utf8(const wchar_t *w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, NULL, 0, NULL, NULL);
    if (n <= 0) return NULL;
    char *s = (char *)malloc((size_t)n);
    if (!s) return NULL;
    if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, s, n, NULL, NULL)) {
        free(s); return NULL;
    }
    return s;
}
static int os_mkdir(const char *path) {
    wchar_t *w=utf8_to_wide(path); if(!w){errno=EINVAL;return -1;}
    int rc=_wmkdir(w); free(w); return rc;
}
static int os_access(const char *path, int mode) {
    wchar_t *w=utf8_to_wide(path); if(!w){errno=EINVAL;return -1;}
    int rc=_waccess(w,mode); free(w); return rc;
}
static int os_unlink(const char *path) {
    wchar_t *w=utf8_to_wide(path); if(!w){errno=EINVAL;return -1;}
    int rc=_wunlink(w); free(w); return rc;
}
static int os_rmdir(const char *path) {
    wchar_t *w=utf8_to_wide(path); if(!w){errno=EINVAL;return -1;}
    int rc=_wrmdir(w); free(w); return rc;
}
static FILE *os_fopen(const char *path, const char *mode) {
    wchar_t *wp=utf8_to_wide(path), *wm=utf8_to_wide(mode);
    if(!wp||!wm){free(wp);free(wm);errno=EINVAL;return NULL;}
    FILE *f=_wfopen(wp,wm); free(wp); free(wm); return f;
}
static char *xstrdup(const char *s) { return _strdup(s); }
#else
static int os_mkdir(const char *path) { return mkdir(path,0755); }
static int os_access(const char *path, int mode) { return access(path,mode); }
static int os_unlink(const char *path) { return unlink(path); }
static int os_rmdir(const char *path) { return rmdir(path); }
static FILE *os_fopen(const char *path, const char *mode) { return fopen(path,mode); }
static long os_getpid(void) { return (long)getpid(); }
static char *xstrdup(const char *s) { return strdup(s); }
#endif

#include "sha256.inc"

static const char *platform_name(void) {
#if defined(_WIN32)
    return "windows";
#elif defined(__APPLE__)
    return "macos";
#elif defined(__linux__)
    return "linux";
#else
    return "unix";
#endif
}

static const char *architecture_name(void) {
#if defined(_M_X64) || defined(__x86_64__)
    return "x86_64";
#elif defined(_M_ARM64) || defined(__aarch64__)
    return "arm64";
#elif defined(_M_IX86) || defined(__i386__)
    return "x86";
#elif defined(_M_ARM) || defined(__arm__)
    return "arm";
#else
    return "unknown";
#endif
}

#if defined(_WIN32)
static bool os_file_id(const char *path,BY_HANDLE_FILE_INFORMATION *id){
    wchar_t *wide=utf8_to_wide(path);
    if(!wide)return false;
    HANDLE file=CreateFileW(wide,0,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                            NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    free(wide);
    if(file==INVALID_HANDLE_VALUE)return false;
    bool ok=GetFileInformationByHandle(file,id)!=0;
    CloseHandle(file);
    return ok;
}
#endif

static bool same_file(const char *a,const char *b){
    if(!strcmp(a,b))return true;
#if defined(_WIN32)
    BY_HANDLE_FILE_INFORMATION x,y;
    return os_file_id(a,&x) && os_file_id(b,&y) &&
           x.dwVolumeSerialNumber==y.dwVolumeSerialNumber &&
           x.nFileIndexHigh==y.nFileIndexHigh && x.nFileIndexLow==y.nFileIndexLow;
#else
    struct stat x,y;
    return !stat(a,&x) && !stat(b,&y) && x.st_dev==y.st_dev && x.st_ino==y.st_ino;
#endif
}

static bool is_sep(char ch) { return ch=='/' || ch=='\\'; }

static int mkdir_p(const char *path) {
    char tmp[PATH_MAX];
    size_t n=strlen(path);
    if(n==0 || n>=sizeof(tmp)) return -1;
    memcpy(tmp,path,n+1);

    char *start=tmp+1;
#if defined(_WIN32)
    if(n>=3 && isalpha((unsigned char)tmp[0]) && tmp[1]==':' && is_sep(tmp[2])) start=tmp+3;
#endif
    for(char *p=start;*p;++p){
        if(is_sep(*p)){
            char keep=*p; *p='\0';
            if(tmp[0] && os_mkdir(tmp) && errno!=EEXIST){*p=keep;return -1;}
            *p=keep;
        }
    }
    if(os_mkdir(tmp) && errno!=EEXIST) return -1;
    return 0;
}

static int parent_dir(const char *path, char *out, size_t outsz) {
    size_t n=strlen(path); if(n>=outsz) return -1;
    memcpy(out,path,n+1);
    char *last=NULL;
    for(char *p=out;*p;++p) if(is_sep(*p)) last=p;
    if(!last){strcpy(out,".");return 0;}
#if defined(_WIN32)
    if(last==out+2 && out[1]==':'){last[1]='\0';return 0;}
#endif
    if(last==out){last[1]='\0';return 0;}
    *last='\0'; return 0;
}

static int write_file(const char *path, const char *data, size_t size, unsigned mode) {
    char parent[PATH_MAX];
    if(parent_dir(path,parent,sizeof(parent))) return -1;
    if(mkdir_p(parent)) return -1;
    FILE *f=os_fopen(path,"wb"); if(!f) return -1;
    if(size && fwrite(data,1,size,f)!=size){fclose(f);return -1;}
    if(fclose(f)) return -1;
#if !defined(_WIN32)
    if(chmod(path,(mode_t)mode)) return -1;
#else
    (void)mode;
#endif
    return 0;
}

static const struct Resource *find_resource(const char *path) {
    for(size_t i=0;i<RESOURCE_COUNT;++i)
        if(strcmp(RESOURCES[i].path,path)==0) return &RESOURCES[i];
    return NULL;
}

static int export_prefix(const char *prefix, const char *dest, bool strip_prefix) {
    size_t plen=strlen(prefix), wrote=0;
    for(size_t i=0;i<RESOURCE_COUNT;++i){
        const struct Resource *r=&RESOURCES[i];
        if(strncmp(r->path,prefix,plen)!=0) continue;
        const char *rel=strip_prefix?r->path+plen:r->path;
        while(*rel=='/') rel++;
        char out[PATH_MAX];
        if(snprintf(out,sizeof(out),"%s/%s",dest,rel)>=(int)sizeof(out)){
            fprintf(stderr,"Path too long while exporting %s\n",r->path);return 1;
        }
        size_t rlen=strlen(rel);bool executable=strncmp(rel,"bin/",4)==0 || (rlen>=3&&!strcmp(rel+rlen-3,".sh")) || (rlen>=3&&!strcmp(rel+rlen-3,".py"));
        unsigned mode=executable?0755u:0644u;
        if(write_file(out,r->data,r->size,mode)){
            fprintf(stderr,"Cannot write %s: %s\n",out,strerror(errno));return 1;
        }
        wrote++;
    }
    if(!wrote){fprintf(stderr,"No embedded resources matched %s\n",prefix);return 1;}
    return 0;
}

static uint32_t utf8_decode(const unsigned char **pp) {
    const unsigned char *p=*pp; uint32_t cp;
    if(*p<0x80){cp=*p++;}
    else if((*p&0xE0)==0xC0 && p[1]){cp=((p[0]&0x1F)<<6)|(p[1]&0x3F);p+=2;}
    else if((*p&0xF0)==0xE0 && p[1] && p[2]){cp=((p[0]&0x0F)<<12)|((p[1]&0x3F)<<6)|(p[2]&0x3F);p+=3;}
    else{cp=*p++;}
    *pp=p; return cp;
}

static const char *greek_translit(uint32_t cp) {
    switch(cp){
        case 0x0391: case 0x03B1: case 0x03AC: case 0x0386: return "a";
        case 0x0392: case 0x03B2: return "b";
        case 0x0393: case 0x03B3: return "g";
        case 0x0394: case 0x03B4: return "d";
        case 0x0395: case 0x03B5: case 0x03AD: case 0x0388: return "e";
        case 0x0396: case 0x03B6: return "z";
        case 0x0397: case 0x03B7: case 0x03AE: case 0x0389: return "h";
        case 0x0398: case 0x03B8: return "th";
        case 0x0399: case 0x03B9: case 0x03AF: case 0x0390: case 0x038A: case 0x03AA: case 0x03CA: return "i";
        case 0x039A: case 0x03BA: return "k";
        case 0x039B: case 0x03BB: return "l";
        case 0x039C: case 0x03BC: return "m";
        case 0x039D: case 0x03BD: return "n";
        case 0x039E: case 0x03BE: return "x";
        case 0x039F: case 0x03BF: case 0x03CC: case 0x038C: return "o";
        case 0x03A0: case 0x03C0: return "p";
        case 0x03A1: case 0x03C1: return "r";
        case 0x03A3: case 0x03C3: case 0x03C2: return "s";
        case 0x03A4: case 0x03C4: return "t";
        case 0x03A5: case 0x03C5: case 0x03CD: case 0x03B0: case 0x038E: case 0x03AB: case 0x03CB: return "y";
        case 0x03A6: case 0x03C6: return "f";
        case 0x03A7: case 0x03C7: return "ch";
        case 0x03A8: case 0x03C8: return "ps";
        case 0x03A9: case 0x03C9: case 0x03CE: case 0x038F: return "w";
        default:return NULL;
    }
}

static void normalize(const char *src, char *dst, size_t cap) {
    const unsigned char *p=(const unsigned char*)src; size_t n=0;
    while(*p && n+1<cap){
        uint32_t cp=utf8_decode(&p); const char *g=greek_translit(cp);
        if(g){while(*g && n+1<cap) dst[n++]=*g++;}
        else if(cp<128) dst[n++]=(char)tolower((unsigned char)cp);
    }
    dst[n]='\0';
}


struct CommandAlias { const char *canonical, *greek; };
static const struct CommandAlias COMMAND_ALIASES[] = {
    {"help","βοήθεια"},{"cpp","συνσυν"},{"literals","σταθερές"},{"version","έκδοση"},{"learn","μάθηση"},{"history","ιστορία"},
    {"search","αναζήτηση"},{"show","δείξε"},{"categories","κατηγορίες"},{"coverage","κάλυψη"},
    {"header","κεφαλίδα"},{"list","λίστα"},{"docs","τεκμηρίωση"},{"man","εγχειρίδιο"},
    {"headers","κεφαλίδες"},{"project","έργο"},{"export","εξαγωγή"},{"catalog","κατάλογος"},
    {"explain","εξήγησε"},{"translate","μετάφρασε"},{"compile","μεταγλώττιση"},{"preprocess","προεπεξεργασία"},
    {"lint","έλεγχος"},{"diagnostics","διαγνωστικά"},{"features","δυνατότητες"},{"doctor","διάγνωση"},
    {"progress","πρόοδος"},{"standards","πρότυπα"},{"portability","φορητότητα"},{"platform","πλατφόρμα"},{"editor","επεξεργαστής"}
};
#define COMMAND_ALIAS_COUNT (sizeof(COMMAND_ALIASES)/sizeof(COMMAND_ALIASES[0]))

static bool normalized_equal(const char *a,const char *b){
    char na[256],nb[256]; normalize(a,na,sizeof(na));normalize(b,nb,sizeof(nb));return !strcmp(na,nb);
}

struct CStandardProfile {
    const char *key,*label,*gcc_mode,*kind;
    int rank;
    bool published,compiler_exact;
};
static const struct CStandardProfile C_STANDARD_PROFILES[] = {
    {"knr","K&R","gnu89","historical-dialect",90,true,false},
    {"c89","C89","c89","published-standard",90,true,true},
    {"c90","C90","c90","published-standard",90,true,true},
    {"c95","C95","iso9899:199409","published-amendment",95,true,true},
    {"c99","C99","c99","published-standard",99,true,true},
    {"c11","C11","c11","published-standard",111,true,true},
    {"c17","C17","c17","published-standard",117,true,true},
    {"c23","C23","c23","published-standard",123,true,true},
    {"c2y","C2y","c2y","draft-work-in-progress",200,false,false},
};
#define C_STANDARD_PROFILE_COUNT (sizeof(C_STANDARD_PROFILES)/sizeof(C_STANDARD_PROFILES[0]))

static const struct CStandardProfile *find_c_standard_profile(const char *input){
    if(!input||!*input)return NULL;
    if(normalized_equal(input,"k&r")||normalized_equal(input,"kr")||normalized_equal(input,"kandr"))input="knr";
    for(size_t i=0;i<C_STANDARD_PROFILE_COUNT;i++)if(normalized_equal(input,C_STANDARD_PROFILES[i].key))return &C_STANDARD_PROFILES[i];
    return NULL;
}
static const char *canonical_c_standard(const char *input){
    const struct CStandardProfile *p=find_c_standard_profile(input);return p?p->key:NULL;
}
static int standard_rank_from_text(const char *text){
    if(!text)return 0;
    for(const char *p=text;*p;p++){
        if(!strncmp(p,"C90",3)||!strncmp(p,"C89",3))return 90;
        if(!strncmp(p,"C95",3))return 95;
        if(!strncmp(p,"C99",3))return 99;
        if(!strncmp(p,"C11",3))return 111;
        if(!strncmp(p,"C17",3))return 117;
        if(!strncmp(p,"C23",3))return 123;
        if(!strncmp(p,"C2y",3)||!strncmp(p,"C2Y",3))return 200;
    }
    return 0;
}
static const char *canonical_command(const char *input){
    if(!input)return NULL;
    for(size_t i=0;i<COMMAND_ALIAS_COUNT;i++)
        if(normalized_equal(input,COMMAND_ALIASES[i].canonical)||normalized_equal(input,COMMAND_ALIASES[i].greek))
            return COMMAND_ALIASES[i].canonical;
    return NULL;
}
static bool longopt_is(const char *arg,const char *english,const char *greek){
    if(!arg||strncmp(arg,"--",2))return false;
    const char *p=arg+2,*eq=strchr(p,'=');char raw[256];size_t n=eq?(size_t)(eq-p):strlen(p);
    if(n>=sizeof(raw))return false;
    memcpy(raw,p,n);raw[n]='\0';
    return normalized_equal(raw,english)||normalized_equal(raw,greek);
}
static const char *longopt_inline_value(const char *arg,const char *english,const char *greek){
    if(!arg||strncmp(arg,"--",2))return NULL;
    const char *eq=strchr(arg+2,'=');if(!eq)return NULL;
    return longopt_is(arg,english,greek)?eq+1:NULL;
}
static int fuzzy_distance_norm(const char *a,const char *b){
    size_t n=strlen(a),m=strlen(b);if(n>255||m>255)return 999;int *d=(int*)malloc((n+1)*(m+1)*sizeof(int));if(!d)return 999;
#define FD(i,j) d[(i)*(m+1)+(j)]
    for(size_t i=0;i<=n;i++)FD(i,0)=(int)i;
    for(size_t j=0;j<=m;j++)FD(0,j)=(int)j;
    for(size_t i=1;i<=n;i++)for(size_t j=1;j<=m;j++){int cost=a[i-1]==b[j-1]?0:1;int v=FD(i-1,j)+1;if(FD(i,j-1)+1<v)v=FD(i,j-1)+1;if(FD(i-1,j-1)+cost<v)v=FD(i-1,j-1)+cost;if(i>1&&j>1&&a[i-1]==b[j-2]&&a[i-2]==b[j-1]&&FD(i-2,j-2)+1<v)v=FD(i-2,j-2)+1;FD(i,j)=v;}
    int out=FD(n,m);free(d);return out;
#undef FD
}
static int fuzzy_distance(const char *a,const char *b){char na[512],nb[512];normalize(a,na,sizeof(na));normalize(b,nb,sizeof(nb));return fuzzy_distance_norm(na,nb);}
static int fuzzy_threshold(const char *s){char n[512];normalize(s,n,sizeof(n));size_t l=strlen(n);return l<=4?1:l<=9?2:l<=16?3:4;}
static void suggest_command(const char *typed,FILE *f){
    struct Hit{int d;size_t i;} hits[3]={{999,0},{999,0},{999,0}};
    for(size_t i=0;i<COMMAND_ALIAS_COUNT;i++){int a=fuzzy_distance(typed,COMMAND_ALIASES[i].canonical),b=fuzzy_distance(typed,COMMAND_ALIASES[i].greek),d=a<b?a:b;for(int k=0;k<3;k++)if(d<hits[k].d){for(int q=2;q>k;q--)hits[q]=hits[q-1];hits[k]=(struct Hit){d,i};break;}}
    int max=fuzzy_threshold(typed);bool any=false;for(int k=0;k<3;k++)if(hits[k].d<=max){if(!any){fprintf(f,"\nΜήπως εννοούσες / Did you mean:\n");any=true;}const struct CommandAlias *x=&COMMAND_ALIASES[hits[k].i];fprintf(f,"  %-18s  %s\n",x->canonical,x->greek);}
}
static void suggest_entries(const char *typed,FILE *f){
    struct EHit{int d;size_t i;} hits[3]={{999,0},{999,0},{999,0}};
    for(size_t i=0;i<ENTRY_COUNT;i++){int a=fuzzy_distance(typed,ENTRIES[i].greek),b=fuzzy_distance(typed,ENTRIES[i].c),d=a<b?a:b;for(int k=0;k<3;k++)if(d<hits[k].d){for(int q=2;q>k;q--)hits[q]=hits[q-1];hits[k]=(struct EHit){d,i};break;}}
    int max=fuzzy_threshold(typed)+1;bool any=false;for(int k=0;k<3;k++)if(hits[k].d<=max){if(!any){fprintf(f,"Μήπως εννοούσες / Did you mean:\n");any=true;}const struct Entry *e=&ENTRIES[hits[k].i];fprintf(f,"  %s  ->  %s\n",e->greek,e->c);}
}

static bool match_entry(const struct Entry *e,const char *query){
    char q[1024];normalize(query,q,sizeof(q));return q[0]&&strstr(e->search_norm,q)!=NULL;
}
static bool alias_list_matches(const char *aliases,const char *q){
    if(!aliases||!*aliases)return false;
    const char *p=aliases;
    while(*p){
        const char *end=strchr(p,'\n');size_t n=end?(size_t)(end-p):strlen(p);
        char raw[512],normed[512];if(n>=sizeof(raw))n=sizeof(raw)-1;memcpy(raw,p,n);raw[n]='\0';
        normalize(raw,normed,sizeof(normed));if(!strcmp(q,normed))return true;
        if(!end) break;
        p=end+1;
    }
    return false;
}
static const struct Entry *find_entry_exact(const char *name){
    /* C identifiers are case-sensitive. Try literal spellings first so that
       PRIX32 and PRIx32, for instance, do not collapse into the same row. */
    if(!name || !*name)return NULL;
    for(size_t i=0;i<ENTRY_COUNT;i++)if(!strcmp(ENTRIES[i].c,name))return &ENTRIES[i];
    for(size_t i=0;i<ENTRY_COUNT;i++){
        const struct Entry *e=&ENTRIES[i];
        if(!strcmp(e->id,name) || !strcmp(e->greek,name) || !strcmp(e->short_name,name))return e;
    }
    char q[1024];normalize(name,q,sizeof(q));
    for(size_t i=0;i<ENTRY_COUNT;i++){
        char a[512],b[512],c[512];
        normalize(ENTRIES[i].greek,a,sizeof(a));normalize(ENTRIES[i].c,b,sizeof(b));normalize(ENTRIES[i].id,c,sizeof(c));
        if(!strcmp(q,a)||!strcmp(q,b)||!strcmp(q,c)||alias_list_matches(ENTRIES[i].c_aliases,q)
           ||(ENTRIES[i].legacy_greek[0] && normalized_equal(ENTRIES[i].legacy_greek,name))
           ||(ENTRIES[i].short_name[0] && normalized_equal(ENTRIES[i].short_name,name))) return &ENTRIES[i];
    }
    return NULL;
}
static const char *category_label(const char *key){
    for(size_t i=0;i<CATEGORY_COUNT;i++) if(!strcmp(CATEGORIES[i].key,key)) return CATEGORIES[i].label;
    return key;
}

/* The command vocabulary is ASCII and precomposed Greek. Both occupy one
   terminal cell per code point. printf field widths would count UTF-8 bytes. */
static void help_row(FILE *f,const char *label,const char *args){
    int cells=0;
    for(const unsigned char *p=(const unsigned char *)label;*p;p++)
        if((*p&0xc0)!=0x80)cells++;
    fprintf(f,"  %s",label);
    if(*args)fprintf(f,"%*s%s",cells<32?32-cells:2,"",args);
    fputc('\n',f);
}

static void usage(FILE *f){
    fprintf(f,"Ελληνικά-C %s  ·  %s/%s\n"
              "Χρήση / Usage    ellinika-c COMMAND [OPTIONS]\n",
            ELLINIKA_VERSION,platform_name(),architecture_name());
    static const char *const rows[][2]={
        {"","Κώδικας / Source"},
        {"compile | μεταγλώττιση","FILE [-o FILE] [--std STD] [-- FLAGS]"},
        {"preprocess | προεπεξεργασία","FILE [--std STD] [-- FLAGS]"},
        {"translate | μετάφρασε","FILE [--to greek|english] [-o FILE]"},
        {"  --to | --προς","greek (el) / english (en)"},
        {"  --short | --σύντομα","Greek short names / σύντομες γραφές"},
        {"  --full | --πλήρη","Greek full names / πλήρεις γραφές"},
        {"explain | εξήγησε","FILE"},
        {"lint | έλεγχος","FILE [--warnings-ok]"},
        {"portability | φορητότητα","FILE [--std STD]"},
        {"","Αναφορά / Reference"},
        {"show | δείξε","NAME [--example[=el|en]]"},
        {"search | αναζήτηση","TERM"},
        {"cpp | συνσυν","[NAME [--example[=el|en]]]  τυπ::έξ_κ"},
        {"  --header | --κεφαλίδα","[HEADER] [--std c++17|c++20|c++23]"},
        {"  --example | --παράδειγμα","el: Ελληνικά / en: C, C++"},
        {"literals | σταθερές","[NAME]   β16(0ab3), β8(52), β2(101010)"},
        {"standards | πρότυπα","STD"},
        {"header | κεφαλίδα","HEADER"},
        {"list | λίστα","[CATEGORY]"},
        {"categories | κατηγορίες",""},
        {"coverage | κάλυψη",""},
        {"learn | μάθηση",""},
        {"history | ιστορία",""},
        {"","Εργαλεία / Tools"},
        {"help | βοήθεια","-h, --help"},
        {"version | έκδοση","--version"},
        {"doctor | διάγνωση",""},
        {"features | δυνατότητες","[--std STD] [--json]"},
        {"diagnostics | διαγνωστικά",""},
        {"progress | πρόοδος",""},
        {"platform | πλατφόρμα","[kit DIR | validate | --schema]"},
        {"editor | επεξεργαστής","TARGET [DIR]"},
        {"","Εξαγωγή / Export"},
        {"docs | τεκμηρίωση","[DIR]"},
        {"headers | κεφαλίδες","[DIR]"},
        {"man | εγχειρίδιο","[DIR]"},
        {"project | έργο","[DIR]"},
        {"export | εξαγωγή","[DIR]"},
        {"catalog | κατάλογος","[FILE]"},
        {"","Επιλογές / Options"},
        {"-o, --output | --έξοδος","FILE"},
        {"--std | --πρότυπο","STD"},
        {"--save | --αποθήκευση","FILE"},
        {"--rules | --κανόνες",""},
        {"--json",""},
        {"--schema | --σχήμα",""},
        {"--cache | --προσωρινή-αποθήκευση",""},
        {"--cached | --από-προσωρινή-αποθήκευση",""},
        {"--warnings-ok | --προειδοποιήσεις-εντάξει",""},
        {"--raw-diagnostics | --ακατέργαστα-διαγνωστικά",""},
        {"","Πρότυπα / Standards"},
        {"C (CC)","knr c89 c90 c95 c99 c11 c17 c23 c2y"},
        {"C++ (CXX)","c++17 c++20 c++23   (.cpp .cc .cxx .C .cppm)"},
        {"Default / Προεπιλογή","c17 / c++17"},
        {"","Υποεντολές / Subcommands"},
        {"docs","install | list | path | update | verify"},
        {"τεκμηρίωση","εγκατάσταση | λίστα | διαδρομή | ενημέρωση"},
        {"docs","status | rehash | hash | manifest-schema"},
        {"τεκμηρίωση","κατάσταση | επανυπολογισμός | κατακερματισμός"},
        {"τεκμηρίωση","επαλήθευση | σχήμα-αποθετηρίου"},
        {"docs trust","status | pin FINGERPRINT | clear"},
        {"τεκμηρίωση εμπιστοσύνη","κατάσταση | όρισε FINGERPRINT | καθάρισε"},
        {"πλατφόρμα","κιτ [DIR] | επικύρωση | --σχήμα"},
        {"platform validate","[--json] [--output FILE] [--text FILE]"},
        {"editor","vim nvim kate vscode sublime textmate all"},
        {"editor test | δοκιμή","[vim|nvim|all]"},
    };
    for(size_t i=0;i<sizeof(rows)/sizeof(*rows);i++){
        if(*rows[i][0])help_row(f,rows[i][0],rows[i][1]);
        else if(*rows[i][1])fprintf(f,"\n%s\n",rows[i][1]);
    }
    fputs("\n  translate main.cpp --to greek --short -o greek.cpp\n"
          "  compile main.c -o main.s -- -S -O0 -fverbose-asm\n"
          "\n  Compiler order    CC/CXX, local gcc/g++ beside ellinika-c, then PATH\n"
          "  Μεταγλωττιστής    CC/CXX, gcc/g++ δίπλα στο ellinika-c, έπειτα PATH\n"
          "\n  After --, compile and preprocess forward flags to the compiler.\n"
          "  Μετά το -- οι επιλογές περνούν αυτούσιες στον μεταγλωττιστή.\n",f);
}

static int cmd_learn(void){
    const struct Resource *r=find_resource("docs/learn.txt");
    if(!r){fprintf(stderr,"Embedded learning guide missing.\n");return 1;}
    fwrite(r->data,1,r->size,stdout);
    return 0;
}

static int cmd_history(void){
    const struct Resource *r=find_resource("docs/history.txt");
    if(!r){fprintf(stderr,"Embedded C history guide missing.\n");return 1;}
    fwrite(r->data,1,r->size,stdout);
    return 0;
}

static bool cpp_profile(const char *s);
static void print_cpp_alias(const struct CppAlias *e,bool detailed);

static int cmd_standards(const char *edition){
    if(cpp_profile(edition)){
        printf("Ελληνικά-C++ %s — supported names / διαθέσιμα ονόματα\n",edition);
        printf("ellinika-c features --std %s\n\n",edition);
        for(size_t i=0;i<CPP_ALIAS_COUNT;i++)
            if(atoi(CPP_ALIASES[i].standard+3)<=atoi(edition+3))
                print_cpp_alias(&CPP_ALIASES[i],false);
        return 0;
    }
    const char *key=canonical_c_standard(edition);
    if(!key){fprintf(stderr,"standards/πρότυπα: επίλεξε knr, c89, c90, c95, c99, c11, c17, c23, c2y, c++17, c++20, c++23\n");return 2;}
    char path[64];snprintf(path,sizeof(path),"docs/standards-%s.txt",key);
    const struct Resource *r=find_resource(path);
    if(!r){fprintf(stderr,"Embedded standards guide missing: %s\n",path);return 1;}
    fwrite(r->data,1,r->size,stdout);return 0;
}

static int cmd_progress(void){
    const struct Resource *r=find_resource("project/PROGRESS.md");
    if(!r){fprintf(stderr,"Embedded progress document missing.\n");return 1;}
    fwrite(r->data,1,r->size,stdout);return 0;
}

static int cmd_platform_status(void){
    const struct Resource *r=find_resource("project/PLATFORM-STATUS.md");
    if(!r){fprintf(stderr,"Embedded platform-status document missing.\n");return 1;}
    fwrite(r->data,1,r->size,stdout);return 0;
}

static int cmd_platform_kit(const char *dest){
    if(!dest||!*dest)dest="./ellinika-c-platform-kit";
    if(mkdir_p(dest)){perror(dest);return 1;}
    int rc=export_prefix("platform-kit/",dest,true);
    if(!rc)printf("Generated native-validation kit: %s\n",dest);
    return rc;
}

struct EditorExportSpec { const char *name,*prefix,*default_dest,*label,*hint; };
static const struct EditorExportSpec EDITOR_EXPORTS[] = {
    {"vim","editor/vim/","./ellinika-c-vim","Vim","Typical install target: ~/.vim"},
    {"nvim","editor/vim/","./ellinika-c-nvim","Neovim","Typical install target: ~/.config/nvim"},
    {"kate","editor/kate/","./ellinika-c-kate","Kate / KSyntaxHighlighting","Typical Linux install target: ~/.local/share/org.kde.syntax-highlighting/syntax"},
    {"vscode","editor/vscode/","./ellinika-c-vscode","Visual Studio Code","Typical desktop extension target: ~/.vscode/extensions/ellinika-c-<version>"},
    {"sublime","editor/sublime/Ellinika-C/","./Ellinika-C","Sublime Text 4","Install the exported Ellinika-C folder inside Sublime Text Packages"},
    {"textmate","editor/textmate/Ellinika-C.tmbundle/","./Ellinika-C.tmbundle","TextMate","Double-click the exported Ellinika-C.tmbundle on macOS or place it in a TextMate Bundles directory"},
};
#define EDITOR_EXPORT_COUNT (sizeof(EDITOR_EXPORTS)/sizeof(EDITOR_EXPORTS[0]))

static const struct EditorExportSpec *editor_export_spec(const char *which){
    if(!which)return NULL;
    for(size_t i=0;i<EDITOR_EXPORT_COUNT;i++)if(normalized_equal(which,EDITOR_EXPORTS[i].name))return &EDITOR_EXPORTS[i];
    if(normalized_equal(which,"vs-code")||normalized_equal(which,"code"))return &EDITOR_EXPORTS[3];
    if(normalized_equal(which,"sublime-text"))return &EDITOR_EXPORTS[4];
    return NULL;
}

static int cmd_editor_export(const char *which,const char *dest){
    if(which&&(normalized_equal(which,"all")||normalized_equal(which,"όλα"))){
        if(!dest||!*dest)dest="./ellinika-c-editors";
        if(mkdir_p(dest)){perror(dest);return 1;}
        int rc=export_prefix("editor/",dest,true);
        if(!rc)printf("Generated all Ελληνικά-C editor integrations: %s\n",dest);
        return rc;
    }
    const struct EditorExportSpec *spec=editor_export_spec(which);
    if(!spec){fprintf(stderr,"editor/επεξεργαστής: supported: vim, nvim, kate, vscode, sublime, textmate, all\n");return 2;}
    if(!dest||!*dest)dest=spec->default_dest;
    if(mkdir_p(dest)){perror(dest);return 1;}
    int rc=export_prefix(spec->prefix,dest,true);
    if(!rc){
        printf("Generated Ελληνικά-C %s support: %s\n",spec->label,dest);
        if(normalized_equal(spec->name,"vim")||normalized_equal(spec->name,"nvim")){
            printf("Filetype: ellinika-c\n");
            printf("Manual activation: :setfiletype ellinika-c\n");
        }
        printf("%s\n",spec->hint);
    }
    return rc;
}

static int print_embedded_text(const char *path){
    const struct Resource *r=find_resource(path);
    if(!r){fprintf(stderr,"Embedded resource missing: %s\n",path);return 1;}
    fwrite(r->data,1,r->size,stdout);
    return 0;
}

static void print_literal(const struct LiteralAlias *e){
    printf("%s(%s) / %s(%s) -> %s%s%s  [%s]\n",e->name,e->example,
           e->short_name,e->example,e->prefix,e->example,e->suffix,e->standard);
}

static size_t literal_matches(const char *name,bool search){
    char query[1024]="";
    if(name)normalize(name,query,sizeof(query));
    if(name && !*query)return 0;
    size_t matches=0;
    for(size_t i=0;i<LITERAL_COUNT;i++){
        const struct LiteralAlias *e=&LITERALS[i];
        const char *affix=*e->prefix?e->prefix:e->suffix;
        char sample[128];
        snprintf(sample,sizeof(sample),"%s%s%s",e->prefix,e->example,e->suffix);
        if(search){
            char fields[1024],normalized[2048];
            snprintf(fields,sizeof(fields),"%s %s %s %s %s %s",e->label,e->name,
                     e->short_name,affix,sample,e->standard);
            normalize(fields,normalized,sizeof(normalized));
            if(!strstr(normalized,query))continue;
        }else if(name && !normalized_equal(name,affix) && !normalized_equal(name,sample) &&
                 !normalized_equal(name,e->name) && !normalized_equal(name,e->short_name))continue;
        print_literal(e);
        matches++;
    }
    return matches;
}

static void print_cpp_alias(const struct CppAlias *e,bool detailed){
    printf("%s",e->name);
    if(*e->short_name)printf(" / %s",e->short_name);
    printf(" -> %s  [C++]",e->target);
    if(*e->header)printf(" <%s>",e->header);
    for(size_t j=0;e->other_headers[j];j++)printf(" <%s>",e->other_headers[j]);
    printf("  [%s]",e->standard);
    if(*e->header){
        if(detailed){
            const char *prefixes[]={CPP_NAMESPACE,CPP_NAMESPACE_SHORT};
            for(size_t i=0;i<2;i++){
                printf("\n  %s::%s",prefixes[i],e->name);
                printf("\n  %s::%s",prefixes[i],e->short_name);
            }
        }else printf("  %s::%s",CPP_NAMESPACE_SHORT,e->name);
    }
    putchar('\n');
}

enum ExampleMode { EX_NONE, EX_GREEK, EX_PLAIN, EX_INVALID };

static enum ExampleMode example_option(const char *arg){
    if(!longopt_is(arg,"example","παράδειγμα"))return EX_INVALID;
    const char *value=longopt_inline_value(arg,"example","παράδειγμα");
    if(!value || !strcmp(value,"el"))return EX_GREEK;
    return !strcmp(value,"en")?EX_PLAIN:EX_INVALID;
}

static int emit_source(const struct SourcePair *pair,enum ExampleMode mode){
    const char *code=mode==EX_GREEK?pair->greek:pair->plain;
    return fputs(code,stdout)==EOF || fflush(stdout)!=0;
}

static size_t cpp_matches(const char *name,bool search,const struct CppAlias **selected){
    char query[2048]="";
    if(name)normalize(name,query,sizeof(query));
    if(name && !*query)return 0;
    size_t matches=0;
    bool qualified=false;
    const char *scope=name?strstr(name,"::"):NULL;
    if(scope && scope-name<256){
        char prefix[256];
        memcpy(prefix,name,(size_t)(scope-name));prefix[scope-name]='\0';
        if(normalized_equal(prefix,CPP_NAMESPACE) || normalized_equal(prefix,CPP_NAMESPACE_SHORT)){
            qualified=true;
            name=scope+2;
            if(!strncmp(name,"std::",5))return 0;
            normalize(name,query,sizeof(query));
        }
    }
    if(!selected && !qualified && (!name || normalized_equal(name,"std") ||
        normalized_equal(name,CPP_NAMESPACE) || normalized_equal(name,CPP_NAMESPACE_SHORT))){
        printf("%s / %s -> std  [C++]\n",CPP_NAMESPACE,CPP_NAMESPACE_SHORT);
        matches++;
    }
    /* Shared terms already have C reference results in a general search. */
    for(size_t i=search?CPP_SHARED_COUNT:0;i<sizeof(CPP_ALIASES)/sizeof(*CPP_ALIASES);i++){
        const struct CppAlias *e=&CPP_ALIASES[i];
        if(qualified && !*e->header)continue;
        if(qualified && (!*name || normalized_equal(name,e->target+5))){
            if(selected){
                if(!*name)return 0;
                *selected=e;return 1;
            }
            print_cpp_alias(e,*name!=0);matches++;continue;
        }
        if(search){
            char fields[1024],normalized[2048];
            snprintf(fields,sizeof(fields),"%s %s %s %s C++",e->name,e->short_name,e->target,e->header);
            normalize(fields,normalized,sizeof(normalized));
            if(!strstr(normalized,query))continue;
        }else if(name && !normalized_equal(name,e->target) && !normalized_equal(name,e->name) &&
                 (!*e->short_name || !normalized_equal(name,e->short_name)))continue;
        if(selected){*selected=e;return 1;}
        print_cpp_alias(e,name && *name && (!search || qualified));
        matches++;
    }
    return matches;
}

static bool cpp_method_matches(const struct CppMethod *m,const char *name){
    return normalized_equal(name,m->target) || normalized_equal(name,m->name) ||
           normalized_equal(name,m->short_name);
}

static int cmd_example(bool cpp,const char *name,const char *opt){
    enum ExampleMode mode=example_option(opt);
    if(mode==EX_INVALID || !*name){
        fputs("Usage: ellinika-c show|cpp NAME --example[=el|en]\n",stderr);
        return 2;
    }
    if(!cpp){
        const struct Entry *e=find_entry_exact(name);
        if(e)return emit_source(&C_PROGRAMS[e-ENTRIES],mode);
    }else if(name[0]=='.' && name[1]){
        for(size_t i=0;i<CPP_METHOD_COUNT;i++){
            const struct CppMethod *m=&CPP_METHODS[i];
            if(cpp_method_matches(m,name+1))
                return emit_source(&CPP_METHOD_PROGRAMS[m->example],mode);
        }
    }
    const struct CppAlias *selected=NULL;
    if(cpp_matches(name,false,&selected))
        return emit_source(&CPP_PROGRAMS[selected-CPP_ALIASES],mode);
    fprintf(stderr,"No example / Δεν βρέθηκε παράδειγμα: %s\n",name);
    return 1;
}

/* Catalog lookup is intentionally independent of the installed compiler.
   A name can be declared by multiple headers, e.g. std::move. */
static bool cpp_in_header(const struct CppAlias *e,const char *header){
    if(!strcmp(e->header,header))return true;
    for(size_t i=0;e->other_headers[i];i++)
        if(!strcmp(e->other_headers[i],header))return true;
    return false;
}

static int cmd_cpp_header(int argc,char **argv){
    const char *header=longopt_inline_value(argv[2],"header","κεφαλίδα");
    const char *mode="c++23";
    int i=3;
    if(!header && i<argc && strncmp(argv[i],"--",2))header=argv[i++];
    if(header && !*header)goto bad;
    if(i<argc){
        if(!longopt_is(argv[i],"std","πρότυπο"))goto bad;
        mode=longopt_inline_value(argv[i++],"std","πρότυπο");
        if(!mode && i<argc)mode=argv[i++];
        if(!mode || !cpp_profile(mode) || i!=argc)goto bad;
    }
    int level=atoi(mode+3);
    for(size_t h=0;h<CPP_HEADER_COUNT;h++){
        const struct CppHeader *guide=&CPP_HEADERS[h];
        if(header && strcmp(header,guide->name))continue;
        if(atoi(guide->standard+3)>level){
            if(!header)continue;
            fprintf(stderr,"<%s> requires / απαιτεί %s\n",header,guide->standard);
            return 1;
        }
        size_t count=0;
        for(size_t j=0;j<CPP_ALIAS_COUNT;j++){
            const struct CppAlias *e=&CPP_ALIASES[j];
            if(atoi(e->standard+3)>level || !cpp_in_header(e,guide->name))continue;
            if(header)print_cpp_alias(e,false);
            count++;
        }
        printf("<%s>  [%s]  %zu names / ονόματα\n",guide->name,mode,count);
        if(header)return 0;
    }
    if(!header)return 0;
    fprintf(stderr,"Unknown C++ header / Άγνωστη κεφαλίδα C++: %s\n",header);
    return 1;
bad:
    fputs("Usage: ellinika-c cpp --header [HEADER] [--std c++17|c++20|c++23]\n",stderr);
    return 2;
}

static void print_cpp_method(const struct CppMethod *m,bool detail,size_t line,size_t count){
    printf(".%s / .%s -> .%s  [C++] <ellinika-c/ellinika_members.hpp>",
           m->name,m->short_name,m->target);
    if(line)printf("  line %zu / γραμμή %zu  x%zu",line,line,count);
    putchar('\n');
    if(detail)printf("  %s\n  %s\n  Example / Παράδειγμα (%s): cpp .%s --example\n",
                     m->summary_el,m->summary_en,m->example_mode,m->target);
}

static int cmd_cpp(const char *name){
    if(name && normalized_equal(name,"register")){
        puts("register  [C++] reserved and unused from C++17. Omit it in new code.");
        puts("Δεσμευμένη λέξη χωρίς χρήση από τη C++17. Παράλειψέ την σε νέο κώδικα.");
        return 0;
    }
    if(name && name[0]=='.'){
        size_t count=0;
        for(size_t i=0;i<CPP_METHOD_COUNT;i++){
            const struct CppMethod *m=&CPP_METHODS[i];
            if(name[1] && !cpp_method_matches(m,name+1))continue;
            print_cpp_method(m,name[1]!=0,0,0);
            count++;
        }
        if(count)return 0;
    }
    if(cpp_matches(name,false,NULL))return 0;
    fprintf(stderr,"Άγνωστο όνομα C++ / Unknown C++ name: %s\n",name?name:"");
    return 1;
}

static int cmd_search(int argc,char **argv){
    if(argc<1){fprintf(stderr,"search: χρειάζεται όρος\n");return 2;}
    char query[2048]="";
    for(int i=0;i<argc;i++){if(i)strncat(query," ",sizeof(query)-strlen(query)-1);strncat(query,argv[i],sizeof(query)-strlen(query)-1);}
    int found=0;
    for(size_t i=0;i<ENTRY_COUNT;i++) if(match_entry(&ENTRIES[i],query)){
        const struct Entry *e=&ENTRIES[i];
        if(e->header[0]) printf("%s -> %s  [%s <%s>]\n  %s\n",e->greek,e->c,e->standard,e->header,e->summary_el);
        else printf("%s -> %s  [%s]\n  %s\n",e->greek,e->c,e->standard,e->summary_el);
        if(e->short_name[0]) printf("  Σύντομη γραφή / Short form  %s\n",e->short_name);
        found++;
    }
    if(cpp_matches(query,true,NULL))found++;
    if(literal_matches(query,true))found++;
    if(!found){fprintf(stderr,"Δεν βρέθηκαν αποτελέσματα.\n");suggest_entries(query,stderr);return 1;} return 0;
}

static int cmd_show(const char *name){
    const struct Entry *e=find_entry_exact(name);
    if(!e){
        if(cpp_matches(name,false,NULL) || literal_matches(name,false))return 0;
        fprintf(stderr,"Δεν υπάρχει ακριβές ταίριασμα για '%s'.\n",name);
        suggest_entries(name,stderr);
        return 1;
    }
    printf("%s  ->  %s\n",e->greek,e->c);
    if(e->c_aliases[0])printf("Επίσης C   : %s\n",e->c_aliases);
    printf("Κατηγορία : %s (%s)\n",category_label(e->category),e->category);
    printf("Είδος      : %s\nΠρότυπο    : %s\n",e->kind,e->standard);
    printf("Alias      : %s\n",e->aliasable?"ναι":"όχι — τεκμηρίωση/έννοια");
    if(e->header[0])printf("Header     : <%s>\n",e->header);
    fputs(e->manual_text, stdout);
    if(e->aliasable) printf("\nΑντιστοίχιση Ελληνικά-C:\n#define %s %s\n",e->greek,e->c);
    else puts("\nΑντιστοίχιση Ελληνικά-C:\nΤεκμηρίωση μόνο — αυτό δεν μετονομάζεται αξιόπιστα με απλό header macro.");
    if(e->aliasable && e->legacy_greek[0]) printf("#define %s %s\n",e->legacy_greek,e->c);
    if(e->short_name[0]) printf("#define %s %s\n",e->short_name,e->c);
    puts("\nΣημαντικό: το Ελληνικά-C δεν αλλάζει τη σημασιολογία, το memory model ή την undefined behavior του C.");
    return 0;
}

static int cmd_list(const char *cat){
    for(size_t i=0;i<ENTRY_COUNT;i++){
        const struct Entry *e=&ENTRIES[i];
        if(cat && strcmp(e->category,cat)) continue;
        printf("%-28s -> %-18s %-28s %s%s\n",e->greek,e->c,e->category,
               e->aliasable?"":"[docs]",e->short_name);
    }
    return 0;
}
static int cmd_categories(void){for(size_t i=0;i<CATEGORY_COUNT;i++)printf("%-24s %s\n",CATEGORIES[i].key,CATEGORIES[i].label);return 0;}
static int cmd_header(const char *arg){
    if(!arg||!*arg){fprintf(stderr,"header: χρειάζεται όνομα header, π.χ. stdint.h\n");return 2;}
    char h[128]; size_t n=strlen(arg),a=0,b=n;
    if(n>=2&&arg[0]=='<'&&arg[n-1]=='>'){a=1;b=n-1;}
    if(b-a>=sizeof(h)){fprintf(stderr,"header: πολύ μεγάλο όνομα\n");return 2;}
    memcpy(h,arg+a,b-a);h[b-a]='\0';
    const struct HeaderAudit *audit=NULL;
    for(size_t i=0;i<HEADER_AUDIT_COUNT;i++)if(!strcmp(HEADER_AUDITS[i].header,h)){audit=&HEADER_AUDITS[i];break;}
    int count=0;for(size_t i=0;i<ENTRY_COUNT;i++)if(!strcmp(ENTRIES[i].header,h))count++;
    if(!count&&!audit){fprintf(stderr,"Δεν υπάρχει standard header <%s> στον ενσωματωμένο χάρτη.\n",h);return 1;}
    printf("<%s> — Ελληνικά-C header reference\n",h);
    printf("Λήμματα: %d\n",count);
    if(audit){printf("Primary audit: %d/%d%s\n",audit->covered,audit->total,audit->covered==audit->total?"  ✓":"");if(audit->missing[0])printf("Λείπουν: %s\n",audit->missing);}
    else puts("Primary audit: δεν έχει ακόμη οριστεί ακριβές manifest.");
    for(size_t i=0;i<CONDITIONAL_AUDIT_COUNT;i++)if(!strcmp(CONDITIONAL_AUDITS[i].header,h)){
        printf("Conditional audit [%s]: %d/%d%s\n",CONDITIONAL_AUDITS[i].label,CONDITIONAL_AUDITS[i].covered,CONDITIONAL_AUDITS[i].total,CONDITIONAL_AUDITS[i].covered==CONDITIONAL_AUDITS[i].total?"  ✓":"");
        if(CONDITIONAL_AUDITS[i].missing[0])printf("  Λείπουν: %s\n",CONDITIONAL_AUDITS[i].missing);
    }
    puts("\nGreek alias                         -> C symbol                     Standard / Short form");
    puts("--------------------------------------------------------------------------");
    for(size_t i=0;i<ENTRY_COUNT;i++)if(!strcmp(ENTRIES[i].header,h))
        printf("%-35s -> %-28s %s%s%s%s\n",ENTRIES[i].greek,ENTRIES[i].c,ENTRIES[i].standard,ENTRIES[i].aliasable?"":" [docs]",ENTRIES[i].short_name[0]?" / ":"",ENTRIES[i].short_name);
    puts("\nHTML: ellinika-c docs ./reference  (δες reference/el/headers/<header>.html)");
    return 0;
}
static int cmd_coverage(void){
    printf("Ελληνικά-C %s — έλεγχος κάλυψης\n\n",ELLINIKA_VERSION);
    printf("Λήμματα                 %zu\n",ENTRY_COUNT);
    printf("Χρησιμοποιήσιμα aliases %d\n",ELLINIKA_ALIAS_COUNT);
    printf("Τεκμηρίωση μόνο          %d\n",ELLINIKA_DOC_ONLY_COUNT);
    printf("Headers με λήμματα       %d\n\n",ELLINIKA_HEADER_COUNT);
    printf("C23 core keywords         %d/%d\n",COVERAGE_KEYWORDS_COVERED,COVERAGE_KEYWORDS_TOTAL);
    printf("Conditional keywords      %d/%d\n",COVERAGE_CONDITIONAL_COVERED,COVERAGE_CONDITIONAL_TOTAL);
    printf("Preprocessor tokens       %d/%d\n",COVERAGE_PP_COVERED,COVERAGE_PP_TOTAL);
    printf("C11 evolution changes     %d/%d\n",COVERAGE_C11_EVOLUTION_DOCUMENTED,COVERAGE_C11_EVOLUTION_TOTAL);
    printf("C17 incorporated DRs      %d/%d (0 major edition changes)\n",COVERAGE_C17_DR_DOCUMENTED,COVERAGE_C17_DR_TOTAL);
    printf("C23 evolution changes     %d/%d\n",COVERAGE_C23_EVOLUTION_DOCUMENTED,COVERAGE_C23_EVOLUTION_TOTAL);
    printf("C23 lifecycle             %d/%d removed; %d/%d deprecated\n",COVERAGE_C23_REMOVED_DOCUMENTED,COVERAGE_C23_REMOVED_TOTAL,COVERAGE_C23_DEPRECATED_DOCUMENTED,COVERAGE_C23_DEPRECATED_TOTAL);
    printf("C++23 keyword mappings    %d/%d (register is reserved and unused)\n",CPP_KEYWORDS,CPP_TOTAL_KEYWORDS);
    printf("C++ header guides         %zu (C++17 through C++23)\n",CPP_HEADER_COUNT);
    printf("C++ opt-in methods        %zu\n",CPP_METHOD_COUNT);
    printf("C++ method example pairs  %zu\n",sizeof(CPP_METHOD_PROGRAMS)/sizeof(*CPP_METHOD_PROGRAMS));
    printf("C++ library names         %zu\n",CPP_LIBRARY_COUNT);
    puts("C++ name inventories (selected names only, overloads excluded)");
    for(size_t i=0;i<sizeof(CPP_INVENTORIES)/sizeof(*CPP_INVENTORIES);i++){
        const struct CppInventory *p=&CPP_INVENTORIES[i];
        printf("  %-20s  %d/%d\n",p->header,p->mapped,p->total);
    }
    printf("C++ example pairs         %zu (reference and header guides)\n",CPP_EXAMPLE_COUNT);
    puts("\nPrimary header audits:");
    for(size_t i=0;i<HEADER_AUDIT_COUNT;i++){
        printf("  %-12s %d/%d%s\n",HEADER_AUDITS[i].header,HEADER_AUDITS[i].covered,HEADER_AUDITS[i].total,HEADER_AUDITS[i].covered==HEADER_AUDITS[i].total?"  ✓":"");
        if(HEADER_AUDITS[i].missing[0])printf("    λείπουν: %s\n",HEADER_AUDITS[i].missing);
    }
    if(CONDITIONAL_AUDIT_COUNT){
        puts("\nConditional / opt-in audits:");
        for(size_t i=0;i<CONDITIONAL_AUDIT_COUNT;i++){
            printf("  %-12s %-42s %d/%d%s\n",CONDITIONAL_AUDITS[i].header,CONDITIONAL_AUDITS[i].label,CONDITIONAL_AUDITS[i].covered,CONDITIONAL_AUDITS[i].total,CONDITIONAL_AUDITS[i].covered==CONDITIONAL_AUDITS[i].total?"  ✓":"");
            if(CONDITIONAL_AUDITS[i].missing[0])printf("    λείπουν: %s\n",CONDITIONAL_AUDITS[i].missing);
        }
    }
    puts("\nΚαι τα 31 C23 standard headers έχουν πλέον explicit primary audit.\nΤα historical/conditional/opt-in profiles εμφανίζονται χωριστά ώστε το 100% να παραμένει ειλικρινές.\nΧρησιμοποίησε `ellinika-c docs` και άνοιξε el/coverage.html ή el/library.html για τον αναλυτικό χάρτη.");
    return 0;
}

static int wait_exec(char *const argv[]);
static int wait_exec_silent(char *const argv[]);
static int wait_exec_capture_stdout(char *const argv[],char **captured,size_t *captured_size);
static char *find_in_path(const char *name);
static int self_executable_path(char *out,size_t cap);

static char *read_whole_file(const char *path,size_t *size_out){
    FILE *f=os_fopen(path,"rb");if(!f)return NULL;if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}long n=ftell(f);if(n<0||n>16*1024*1024){fclose(f);return NULL;}rewind(f);char *buf=(char*)malloc((size_t)n+1);if(!buf){fclose(f);return NULL;}size_t got=fread(buf,1,(size_t)n,f);fclose(f);if(got!=(size_t)n){free(buf);return NULL;}buf[got]='\0';if(size_out)*size_out=got;return buf;
}

typedef struct { const char *p,*end; int depth; } JsonCursor;
static void json_ws(JsonCursor *j){while(j->p<j->end&&(*j->p==' '||*j->p=='\t'||*j->p=='\r'||*j->p=='\n'))j->p++;}
static bool json_value(JsonCursor *j);
static bool json_string(JsonCursor *j){
    if(j->p>=j->end||*j->p!='"')return false;
    j->p++;
    while(j->p<j->end){unsigned char c=(unsigned char)*j->p++;if(c=='"')return true;if(c<0x20)return false;if(c=='\\'){if(j->p>=j->end)return false;char e=*j->p++;if(strchr("\"\\/bfnrt",e))continue;if(e=='u'){for(int i=0;i<4;i++){if(j->p>=j->end||!isxdigit((unsigned char)*j->p++))return false;}continue;}return false;}}
    return false;
}
static bool json_number(JsonCursor *j){
    const char *p=j->p;if(p<j->end&&*p=='-')p++;if(p>=j->end)return false;if(*p=='0')p++;else{if(!isdigit((unsigned char)*p))return false;while(p<j->end&&isdigit((unsigned char)*p))p++;}if(p<j->end&&*p=='.'){p++;if(p>=j->end||!isdigit((unsigned char)*p))return false;while(p<j->end&&isdigit((unsigned char)*p))p++;}if(p<j->end&&(*p=='e'||*p=='E')){p++;if(p<j->end&&(*p=='+'||*p=='-'))p++;if(p>=j->end||!isdigit((unsigned char)*p))return false;while(p<j->end&&isdigit((unsigned char)*p))p++;}j->p=p;return true;
}
static bool json_lit(JsonCursor *j,const char *x){size_t n=strlen(x);if((size_t)(j->end-j->p)<n||memcmp(j->p,x,n))return false;j->p+=n;return true;}
static bool json_value(JsonCursor *j){
    if(j->depth>128)return false;
    json_ws(j);if(j->p>=j->end)return false;
    if(*j->p=='"')return json_string(j);
    if(*j->p=='{'){j->p++;j->depth++;json_ws(j);if(j->p<j->end&&*j->p=='}'){j->p++;j->depth--;return true;}for(;;){json_ws(j);if(!json_string(j))return false;json_ws(j);if(j->p>=j->end||*j->p++!=':')return false;if(!json_value(j))return false;json_ws(j);if(j->p<j->end&&*j->p==','){j->p++;continue;}if(j->p<j->end&&*j->p=='}'){j->p++;j->depth--;return true;}return false;}}
    if(*j->p=='['){j->p++;j->depth++;json_ws(j);if(j->p<j->end&&*j->p==']'){j->p++;j->depth--;return true;}for(;;){if(!json_value(j))return false;json_ws(j);if(j->p<j->end&&*j->p==','){j->p++;continue;}if(j->p<j->end&&*j->p==']'){j->p++;j->depth--;return true;}return false;}}
    if(*j->p=='t')return json_lit(j,"true");
    if(*j->p=='f')return json_lit(j,"false");
    if(*j->p=='n')return json_lit(j,"null");
    return json_number(j);
}
static bool json_valid_object(const char *s,size_t n){JsonCursor j={s,s+n,0};json_ws(&j);if(j.p>=j.end||*j.p!='{')return false;if(!json_value(&j))return false;json_ws(&j);return j.p==j.end;}

static int docs_root(char *out,size_t cap){
    const char *forced=getenv("ELLINIKA_C_DOCS_DIR");if(forced&&*forced)return snprintf(out,cap,"%s",forced)>=(int)cap?-1:0;
#if defined(_WIN32)
    const char *base=getenv("LOCALAPPDATA");if(!base||!*base)base=getenv("USERPROFILE");if(!base)return -1;return snprintf(out,cap,"%s/ellinika-c/docs",base)>=(int)cap?-1:0;
#elif defined(__APPLE__)
    const char *home=getenv("HOME");if(!home)return -1;return snprintf(out,cap,"%s/Library/Application Support/ellinika-c/docs",home)>=(int)cap?-1:0;
#else
    const char *xdg=getenv("XDG_DATA_HOME"),*home=getenv("HOME");if(xdg&&*xdg)return snprintf(out,cap,"%s/ellinika-c/docs",xdg)>=(int)cap?-1:0;if(!home)return -1;return snprintf(out,cap,"%s/.local/share/ellinika-c/docs",home)>=(int)cap?-1:0;
#endif
}
static const char *path_basename_simple(const char *p){const char *b=p;for(;*p;p++)if(is_sep(*p))b=p+1;return b;}
static int path_join(char *out,size_t cap,const char *a,const char *b){size_t na=strlen(a),nb=strlen(b);bool slash=na>0&&!is_sep(a[na-1]);if(na+(slash?1u:0u)+nb+1>cap)return -1;memcpy(out,a,na);size_t n=na;if(slash)out[n++]='/';memcpy(out+n,b,nb);out[n+nb]='\0';return 0;}
#include "community.inc"
static int cmd_docs(const char *dest){if(mkdir_p(dest)){perror(dest);return 1;}int rc=export_prefix("docs/site/",dest,true);if(!rc&&write_community_js(dest)){fprintf(stderr,"Could not generate community-data.js\n");rc=1;}if(!rc)printf("Generated static HTML reference: %s/index.html\n",dest);return rc;}
static int cmd_man(const char *dest){if(mkdir_p(dest)){perror(dest);return 1;}int rc=export_prefix("man/",dest,true);if(!rc)printf("Generated man pages in: %s\n",dest);return rc;}
static int cmd_headers(const char *dest){if(mkdir_p(dest)){perror(dest);return 1;}int rc=export_prefix("include/",dest,true);if(!rc)printf("Generated headers in: %s/ellinika-c\n",dest);return rc;}
static int cmd_project(const char *dest){if(mkdir_p(dest)){perror(dest);return 1;}int rc=export_prefix("project/",dest,true);if(!rc)printf("Generated project continuity bundle in: %s\n",dest);return rc;}
static int cmd_export(const char *dest){
    if(mkdir_p(dest)){perror(dest);return 1;}
    for(size_t i=0;i<RESOURCE_COUNT;i++){
        char out[PATH_MAX];if(snprintf(out,sizeof(out),"%s/%s",dest,RESOURCES[i].path)>=(int)sizeof(out))return 1;
        if(write_file(out,RESOURCES[i].data,RESOURCES[i].size,0644u)){fprintf(stderr,"Cannot write %s: %s\n",out,strerror(errno));return 1;}
    }
    printf("Exported embedded Ελληνικά-C resources to: %s\n",dest);return 0;
}
static int cmd_catalog(const char *dest){
    const struct Resource *r=find_resource("docs/catalog.json");if(!r){fprintf(stderr,"Embedded catalog missing.\n");return 1;}
    if(!dest||!strcmp(dest,"-")){fwrite(r->data,1,r->size,stdout);return 0;}
    if(write_file(dest,r->data,r->size,0644u)){fprintf(stderr,"Cannot write %s: %s\n",dest,strerror(errno));return 1;}
    printf("Generated catalog: %s\n",dest);return 0;
}


static char *read_entire_file(const char *path,size_t *out_size){
    FILE *f=os_fopen(path,"rb");
    if(!f)return NULL;
    if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}
    long n=ftell(f);if(n<0){fclose(f);return NULL;}
    if(fseek(f,0,SEEK_SET)){fclose(f);return NULL;}
    char *buf=(char*)malloc((size_t)n+1);if(!buf){fclose(f);return NULL;}
    size_t got=fread(buf,1,(size_t)n,f);fclose(f);
    if(got!=(size_t)n){free(buf);return NULL;}
    buf[got]='\0';if(out_size)*out_size=got;return buf;
}

static bool ident_byte(unsigned char c){return c>=0x80 || c=='_' || isalnum(c);}

static const struct Entry *find_greek_alias_token(const char *p,size_t n){
    for(size_t i=0;i<ENTRY_COUNT;i++){
        const struct Entry *e=&ENTRIES[i];
        if(!e->aliasable)continue;
        if(e->legacy_greek[0] && strlen(e->legacy_greek)==n && !memcmp(p,e->legacy_greek,n))return e;
        size_t g=strlen(e->greek);
        if(g==n && !memcmp(p,e->greek,n))return e;
        if(e->short_name[0] && strlen(e->short_name)==n && !memcmp(p,e->short_name,n))return e;
    }
    return NULL;
}

/* Skip a preprocessing number as a unit. In particular a C23 digit separator
   is not an opening quote. Leave validation of bases and suffixes to CC. */
static size_t pp_number_end(const char *s,size_t n,size_t i){
    size_t start=i;
    while(i<n){
        unsigned char c=(unsigned char)s[i];
        if(isalnum(c) || c=='_' || c=='.'){i++;continue;}
        if(c=='\'' && i+1<n && isalnum((unsigned char)s[i+1])){i++;continue;}
        if((c=='+' || c=='-') && i>start && strchr("eEpP",s[i-1])){i++;continue;}
        break;
    }
    return i;
}

static bool cpp_source(const char *src);
static bool tr_continued(const char *s,size_t newline);
static size_t tr_quoted(const char *s,size_t n,size_t i,bool cpp);
static const struct CppAlias *tr_cpp_alias(const char *p,size_t n,bool greek,bool member);
#include "lint.inc"

static bool token_equals_line_item(const char *list,const char *p,size_t n){
    const char *q=list;
    while(q&&*q){
        const char *end=strchr(q,'\n');size_t m=end?(size_t)(end-q):strlen(q);
        if(m==n&&!memcmp(q,p,n))return true;
        if(!end)break;
        q=end+1;
    }
    return false;
}
static const struct Entry *find_c_symbol_token(const char *p,size_t n){
    for(size_t i=0;i<ENTRY_COUNT;i++){
        const struct Entry *e=&ENTRIES[i];
        size_t c=strlen(e->c);
        if((c==n&&!memcmp(p,e->c,n))||token_equals_line_item(e->c_aliases,p,n))return e;
    }
    return NULL;
}

static bool shim_include_line(const char *p,size_t n){
    size_t i=0;while(i<n&&(p[i]==' '||p[i]=='\t'))i++;
    if(i>=n||p[i]!='#')return false;
    i++;while(i<n&&(p[i]==' '||p[i]=='\t'))i++;
    if(i+7>n||memcmp(p+i,"include",7))return false;
    const char *needles[]={"ellinika-c/","ellinika.h","ελληνικά.h"};
    for(size_t k=0;k<sizeof(needles)/sizeof(needles[0]);k++){
        size_t m=strlen(needles[k]);
        for(size_t j=i+7;j+m<=n;j++)if(!memcmp(p+j,needles[k],m))return true;
    }
    return false;
}

static char *without_shim_includes(const char *src,size_t len,size_t *new_len){
    char *out=(char*)malloc(len+1);if(!out)return NULL;
    size_t r=0,w=0;
    while(r<len){
        size_t start=r;while(r<len&&src[r]!='\n')r++;size_t end=r;
        bool skip=shim_include_line(src+start,end-start);
        if(!skip){memcpy(out+w,src+start,end-start);w+=end-start;}
        if(r<len&&src[r]=='\n'){out[w++]='\n';r++;}
    }
    out[w]='\0';if(new_len)*new_len=w;return out;
}

enum LexState { LEX_NORMAL, LEX_LINE_COMMENT, LEX_BLOCK_COMMENT, LEX_STRING, LEX_CHAR };

struct LiteralUse {size_t count,line;};

/* A helper consumes one unprefixed literal token. Recreate it from the
   original bytes, never by converting a decimal through binary floating point. */
static size_t literal_call(const char *s,size_t len,size_t i,size_t j,FILE *out,
                           struct LiteralUse *uses,size_t line,bool cpp){
    if((unsigned char)s[i]<128)return 0;
    size_t k;
    for(k=0;k<LITERAL_COUNT;k++){
        const struct LiteralAlias *e=&LITERALS[k];
        if((j-i==strlen(e->name) && !memcmp(s+i,e->name,j-i)) ||
           (j-i==strlen(e->short_name) && !memcmp(s+i,e->short_name,j-i)))break;
    }
    if(k==LITERAL_COUNT)return 0;
    const struct LiteralAlias *e=&LITERALS[k];
    if(cpp && *e->suffix)return 0; /* Decimal helper macros exist only in C. */
    while(j<len && isspace((unsigned char)s[j]))j++;
    if(j==len || s[j++]!='(')return 0;
    while(j<len && isspace((unsigned char)s[j]))j++;
    size_t value=j;
    j=pp_number_end(s,len,j);
    if(value==j)return 0;
    size_t end=j;
    while(j<len && isspace((unsigned char)s[j]))j++;
    if(j==len || s[j]!=')')return 0;
    if(uses && !uses[k].count++)uses[k].line=line;
    if(out){
        /* Avoid joining a following + or - to 0xFE as part of a pp-number. */
        if(i && s[i-1]=='.')fputc(' ',out);
        fputs(e->prefix,out);fwrite(s+value,1,end-value,out);fputs(e->suffix,out);
        if(j+1<len && (ident_byte((unsigned char)s[j+1]) || s[j+1]=='.' ||
           ((s[j+1]=='+' || s[j+1]=='-') && !*e->suffix && strchr("eEpP",s[end-1]))))
            fputc(' ',out);
        for(size_t t=i;t<j;t++)if(s[t]=='\n')fputc('\n',out);
    }
    return j+1;
}

static int scan_alias_tokens(const char *src,size_t len,size_t *counts,size_t *first_line,size_t *header_use,FILE *translated,struct LiteralUse *literal_uses){
    enum LexState st=LEX_NORMAL;size_t line=1;
    for(size_t i=0;i<len;){
        unsigned char c=(unsigned char)src[i];
        if(st==LEX_NORMAL){
            if(c=='/'&&i+1<len&&src[i+1]=='/'){if(translated)fwrite(src+i,1,2,translated);i+=2;st=LEX_LINE_COMMENT;continue;}
            if(c=='/'&&i+1<len&&src[i+1]=='*'){if(translated)fwrite(src+i,1,2,translated);i+=2;st=LEX_BLOCK_COMMENT;continue;}
            if(c=='"'){if(translated)fputc(c,translated);i++;st=LEX_STRING;continue;}
            if(c=='\''){if(translated)fputc(c,translated);i++;st=LEX_CHAR;continue;}
            if(isdigit(c) || (c=='.' && i+1<len && isdigit((unsigned char)src[i+1]))){
                size_t end=pp_number_end(src,len,i);
                if(translated)fwrite(src+i,1,end-i,translated);
                i=end;continue;
            }
            if(ident_byte(c) && !(c>='0'&&c<='9')){
                size_t j=i+1;while(j<len&&ident_byte((unsigned char)src[j]))j++;
                size_t end=literal_call(src,len,i,j,translated,literal_uses,line,false);
                if(end){
                    while(i<end)if(src[i++]=='\n')line++;
                    continue;
                }
                const struct Entry *e=find_greek_alias_token(src+i,j-i);
                if(e){
                    size_t idx=(size_t)(e-ENTRIES);counts[idx]++;if(first_line[idx]==0)first_line[idx]=line;if(header_use)header_use[idx]++;
                    if(translated)fputs(e->c,translated);
                }else{
                    if(header_use){const struct Entry *ce=find_c_symbol_token(src+i,j-i);if(ce){size_t idx=(size_t)(ce-ENTRIES);header_use[idx]++;if(first_line&&first_line[idx]==0)first_line[idx]=line;}}
                    if(translated)fwrite(src+i,1,j-i,translated);
                }
                i=j;continue;
            }
            if(translated)fputc(c,translated);
            if(c=='\n')line++;
            i++;continue;
        }
        if(st==LEX_LINE_COMMENT){if(translated)fputc(c,translated);i++;if(c=='\n'){line++;st=LEX_NORMAL;}continue;}
        if(st==LEX_BLOCK_COMMENT){
            if(c=='*'&&i+1<len&&src[i+1]=='/'){if(translated)fwrite(src+i,1,2,translated);i+=2;st=LEX_NORMAL;continue;}
            if(translated)fputc(c,translated);
            if(c=='\n')line++;
            i++;continue;
        }
        if(st==LEX_STRING||st==LEX_CHAR){
            if(translated)fputc(c,translated);
            i++;
            if(c=='\\'&&i<len){if(translated)fputc((unsigned char)src[i],translated);if(src[i]=='\n')line++;i++;continue;}
            if(c=='\n')line++;
            if((st==LEX_STRING&&c=='"')||(st==LEX_CHAR&&c=='\''))st=LEX_NORMAL;
            continue;
        }
    }
    return 0;
}

static int cmd_explain_source(const char *path){
    size_t len=0;char *src=read_entire_file(path,&len);if(!src){fprintf(stderr,"Δεν διαβάζεται: %s\n",path);return 2;}
    size_t *counts=(size_t*)calloc(ENTRY_COUNT,sizeof(*counts)),*first=(size_t*)calloc(ENTRY_COUNT,sizeof(*first));
    if(!counts||!first){free(src);free(counts);free(first);return 2;}
    struct LiteralUse literals[LITERAL_COUNT]={0};
    scan_alias_tokens(src,len,counts,first,NULL,NULL,literals);
    printf("Ελληνικά-C — εξήγηση %s\n\n",path);size_t found=0;
    for(size_t i=0;i<ENTRY_COUNT;i++)if(counts[i]){
        const struct Entry *e=&ENTRIES[i];
        printf("%-32s -> %-22s  γραμμή %-4zu  x%zu\n",e->greek,e->c,first[i],counts[i]);
        if(e->short_name[0]) printf("  %s → %s\n",e->short_name,e->c);
        printf("  %s",e->summary_el);
        if(e->header[0])printf("  [%s <%s>]",e->standard,e->header);else printf("  [%s]",e->standard);
        printf("\n\n");found++;
    }
    for(size_t i=0;i<LITERAL_COUNT;i++)if(literals[i].count){
        printf("γραμμή %zu  x%zu  ",literals[i].line,literals[i].count);
        print_literal(&LITERALS[i]);found++;
    }
    if(!found)puts("Δεν βρέθηκαν Ελληνικά-C aliases στο source.");
    else printf("Σύνολο διαφορετικών όρων: %zu\n",found);
    free(src);free(counts);free(first);return 0;
}

static int entry_newer_than_profile(const struct Entry *e,const char *profile);

static int token_has_nonascii(const char *p,size_t n){for(size_t i=0;i<n;i++)if((unsigned char)p[i]>=0x80)return 1;return 0;}
#include "translate.inc"

static void write_ascii_identifier(FILE *out,const char *p,size_t n){
    static const char hex[]="0123456789abcdef";fputs("ellc_u_",out);
    for(size_t i=0;i<n;i++){unsigned char c=(unsigned char)p[i];fputc(hex[c>>4],out);fputc(hex[c&15],out);}
}
static int translate_historical_tokens(const char *src,size_t len,FILE *out){
    enum LexState st=LEX_NORMAL;
    for(size_t i=0;i<len;){
        unsigned char c=(unsigned char)src[i];
        if(st==LEX_NORMAL){
            if(c=='/'&&i+1<len&&src[i+1]=='/'){fwrite(src+i,1,2,out);i+=2;st=LEX_LINE_COMMENT;continue;}
            if(c=='/'&&i+1<len&&src[i+1]=='*'){fwrite(src+i,1,2,out);i+=2;st=LEX_BLOCK_COMMENT;continue;}
            if(c=='"'){fputc(c,out);i++;st=LEX_STRING;continue;}
            if(c=='\''){fputc(c,out);i++;st=LEX_CHAR;continue;}
            if(ident_byte(c)&&!(c>='0'&&c<='9')){
                size_t j=i+1;while(j<len&&ident_byte((unsigned char)src[j]))j++;
                size_t end=literal_call(src,len,i,j,out,NULL,0,false);
                if(end){i=end;continue;}
                const struct Entry *e=find_greek_alias_token(src+i,j-i);
                if(e)fputs(e->c,out);
                else if(token_has_nonascii(src+i,j-i))write_ascii_identifier(out,src+i,j-i);
                else fwrite(src+i,1,j-i,out);
                i=j;continue;
            }
            fputc(c,out);i++;continue;
        }
        if(st==LEX_LINE_COMMENT){fputc(c,out);i++;if(c=='\n')st=LEX_NORMAL;continue;}
        if(st==LEX_BLOCK_COMMENT){if(c=='*'&&i+1<len&&src[i+1]=='/'){fwrite(src+i,1,2,out);i+=2;st=LEX_NORMAL;continue;}fputc(c,out);i++;continue;}
        if(st==LEX_STRING||st==LEX_CHAR){fputc(c,out);i++;if(c=='\\'&&i<len){fputc((unsigned char)src[i],out);i++;continue;}if((st==LEX_STRING&&c=='"')||(st==LEX_CHAR&&c=='\''))st=LEX_NORMAL;continue;}
    }
    return 0;
}
static int build_historical_bridge_source(const char *path,const char *profile,const char *tmp,char *outpath,size_t outcap){
    size_t len=0;char *raw=read_entire_file(path,&len);if(!raw)return 2;
    size_t clean_len=0;char *src=without_shim_includes(raw,len,&clean_len);free(raw);if(!src)return 2;
    size_t *counts=(size_t*)calloc(ENTRY_COUNT,sizeof(*counts)),*first=(size_t*)calloc(ENTRY_COUNT,sizeof(*first)),*uses=(size_t*)calloc(ENTRY_COUNT,sizeof(*uses));
    if(!counts||!first||!uses){free(src);free(counts);free(first);free(uses);return 2;}
    scan_alias_tokens(src,clean_len,counts,first,uses,NULL,NULL);
    int bad=0;
    for(size_t i=0;i<ENTRY_COUNT;i++)if(uses[i]&&entry_newer_than_profile(&ENTRIES[i],profile)){
        const struct CStandardProfile *p=find_c_standard_profile(profile);
        fprintf(stderr,"compile: `%s` / `%s` belongs to %s and is unavailable in %s (%s)%s.\n",ENTRIES[i].greek,ENTRIES[i].c,ENTRIES[i].standard,p?p->key:profile,p?p->label:profile,(p&&!p->published)?" draft profile":"");
        if(first[i])fprintf(stderr,"  source line: %zu\n",first[i]);
        bad=1;
    }
    if(bad){free(src);free(counts);free(first);free(uses);return 2;}
    if(snprintf(outpath,outcap,"%s/historical-bridge.c",tmp)>=(int)outcap){free(src);free(counts);free(first);free(uses);return 2;}
    FILE *out=os_fopen(outpath,"wb");if(!out){free(src);free(counts);free(first);free(uses);return 2;}
    fprintf(out,"/* Ελληνικά-C %s historical bridge for %s. */\n",ELLINIKA_VERSION,profile);
    const char *headers[128];size_t hcount=0;
    for(size_t i=0;i<ENTRY_COUNT;i++)if(uses[i]&&ENTRIES[i].header[0]){
        const char *h=ENTRIES[i].header;bool seen=false;for(size_t j=0;j<hcount;j++)if(!strcmp(headers[j],h)){seen=true;break;}
        if(!seen&&hcount<sizeof(headers)/sizeof(headers[0]))headers[hcount++]=h;
    }
    for(size_t i=0;i<hcount;i++)fprintf(out,"#include <%s>\n",headers[i]);
    fprintf(out,"#line 1 \"");for(const char *q=path;*q;q++){if(*q=='\\'||*q=='\"')fputc('\\',out);fputc(*q,out);}fprintf(out,"\"\n");
    translate_historical_tokens(src,clean_len,out);
    int rc=fclose(out)?2:0;free(src);free(counts);free(first);free(uses);return rc;
}

#if defined(_WIN32)
static bool executable_file(const char *path){
    wchar_t *wide=utf8_to_wide(path);
    if(!wide)return false;
    DWORD attrs=GetFileAttributesW(wide);
    free(wide);
    return attrs!=INVALID_FILE_ATTRIBUTES && !(attrs&FILE_ATTRIBUTE_DIRECTORY);
}
static char *find_in_path(const char *name){
    wchar_t *wn=utf8_to_wide(name);if(!wn)return NULL;
    if(wcschr(wn,L'\\')||wcschr(wn,L'/')||(wcslen(wn)>1&&wn[1]==L':')){
        free(wn);return executable_file(name)?xstrdup(name):NULL;
    }
    /* Search only configured directories, never an implicit current folder. */
    const wchar_t *path=_wgetenv(L"PATH");
    if(!path || !*path){free(wn);return NULL;}
    DWORD need=SearchPathW(path,wn,NULL,0,NULL,NULL);
    wchar_t *buf=NULL;
    if(!need){need=SearchPathW(path,wn,L".exe",0,NULL,NULL);}
    if(need){
        buf=(wchar_t*)malloc(((size_t)need+2)*sizeof(*buf));
        if(buf){
            DWORD got=SearchPathW(path,wn,NULL,need+1,buf,NULL);
            if(!got) got=SearchPathW(path,wn,L".exe",need+1,buf,NULL);
            if(!got){free(buf);buf=NULL;}
        }
    }
    free(wn);if(!buf)return NULL;
    char *out=wide_to_utf8(buf);
    free(buf);
    if(out && !executable_file(out)){free(out);return NULL;}
    return out;
}
#else
static bool executable_file(const char *path){
    struct stat st;
    return stat(path,&st)==0 && S_ISREG(st.st_mode) && os_access(path,X_OK)==0;
}
static char *find_in_path(const char *name){
    if(strchr(name,'/'))return executable_file(name)?xstrdup(name):NULL;
    const char *path=getenv("PATH");if(!path)path="/usr/bin:/bin";
    if(!*path)return NULL;
    size_t n=strlen(path);char *copy=(char*)malloc(n+1);if(!copy)return NULL;memcpy(copy,path,n+1);
    char *cur=copy;
    while(cur){
        char *sep=strchr(cur,':');if(sep)*sep='\0';
        const char *dir=*cur?cur:".";char p[PATH_MAX];
        if(snprintf(p,sizeof(p),"%s/%s",dir,name)<(int)sizeof(p)&&executable_file(p)){free(copy);return xstrdup(p);}
        if(!sep) break;
        cur=sep+1;
    }
    free(copy);return NULL;
}
#endif

enum CompilerKind { COMPILER_GNUISH, COMPILER_MSVC };
struct Compiler { char *path; enum CompilerKind kind; };

#if defined(_WIN32)
static bool ends_with_ci(const char *s,const char *suffix){
    size_t a=strlen(s),b=strlen(suffix);if(b>a)return false;s+=a-b;
    while(*s&&*suffix){if(tolower((unsigned char)*s++)!=tolower((unsigned char)*suffix++))return false;}return true;
}
#endif
static int ascii_casecmp(const char *a,const char *b){
    while(*a&&*b){int ca=tolower((unsigned char)*a),cb=tolower((unsigned char)*b);if(ca!=cb)return ca-cb;a++;b++;}
    return (unsigned char)*a-(unsigned char)*b;
}
static enum CompilerKind compiler_kind(const char *path){
    const char *base=path;for(const char *p=path;*p;p++)if(is_sep(*p))base=p+1;
    if(!ascii_casecmp(base,"cl")||!ascii_casecmp(base,"cl.exe")||!ascii_casecmp(base,"clang-cl")||!ascii_casecmp(base,"clang-cl.exe"))return COMPILER_MSVC;
    return COMPILER_GNUISH;
}

static bool cpp_source(const char *src){
    const char *ext=strrchr(src,'.');
    return ext && (!strcmp(ext,".C") || !strcasecmp(ext,".cpp") ||
                   !strcasecmp(ext,".cc") || !strcasecmp(ext,".cxx") ||
                   !strcmp(ext,".H") || !strcasecmp(ext,".hpp") ||
                   !strcasecmp(ext,".hh") || !strcasecmp(ext,".hxx") ||
                   !strcasecmp(ext,".cppm") || !strcasecmp(ext,".ixx"));
}

static bool cpp_profile(const char *s){
    return !strcmp(s,"c++17") || !strcmp(s,"c++20") || !strcmp(s,"c++23");
}

/* GCC One dispatches on the name it is run under. Resolve our own
   executable, never the g++ link, and do not implicitly search the caller's
   working directory. Explicit CC and CXX selections always take priority. */
static char *companion_driver(bool cpp){
    char self[PATH_MAX],dir[PATH_MAX],candidate[PATH_MAX];
    if(self_executable_path(self,sizeof(self)) || parent_dir(self,dir,sizeof(dir)))return NULL;
#if defined(_WIN32)
    const char *name=cpp?"g++.exe":"gcc.exe";
#else
    if(self[0]!='/')return NULL;
    const char *name=cpp?"g++":"gcc";
#endif
    if(path_join(candidate,sizeof(candidate),dir,name) || !executable_file(candidate) ||
       same_file(self,candidate))return NULL;
    return xstrdup(candidate);
}

static struct Compiler find_driver(bool cpp){
    struct Compiler out={NULL,COMPILER_GNUISH};
    const char *configured=getenv(cpp?"CXX":"CC");
    if(configured && *configured){
        out.path=find_in_path(configured);
        if(out.path)out.kind=compiler_kind(out.path);
        return out;
    }
    out.path=companion_driver(cpp);
    if(out.path)return out;
#if defined(_WIN32)
    const char *c_names[]={"cc.exe","gcc.exe","clang.exe","cl.exe","clang-cl.exe",NULL};
    const char *cpp_names[]={"g++.exe","clang++.exe","cl.exe","clang-cl.exe",NULL};
#else
    const char *c_names[]={"cc","gcc","clang",NULL};
    const char *cpp_names[]={"c++","g++","clang++",NULL};
#endif
    const char **names=cpp?cpp_names:c_names;
    for(size_t i=0;names[i];i++){
        out.path=find_in_path(names[i]);
        if(out.path){out.kind=compiler_kind(out.path);return out;}
    }
    return out;
}

static struct Compiler find_compiler(void){return find_driver(false);}

static int wait_exec(char *const argv[]){
#if defined(_WIN32)
    size_t count=0;while(argv[count])count++;
    wchar_t **wa=(wchar_t**)calloc(count+1,sizeof(*wa));if(!wa)return 2;
    for(size_t i=0;i<count;i++){wa[i]=utf8_to_wide(argv[i]);if(!wa[i]){for(size_t j=0;j<i;j++)free(wa[j]);free(wa);return 2;}}
    intptr_t rc=_wspawnv(_P_WAIT,wa[0],(const wchar_t *const*)wa);
    for(size_t i=0;i<count;i++)free(wa[i]);free(wa);
    if(rc==-1){perror("spawn");return 127;}return (int)rc;
#else
    pid_t pid=fork();if(pid<0){perror("fork");return 2;}
    if(pid==0){execv(argv[0],argv);perror(argv[0]);_exit(127);}
    int st=0;while(waitpid(pid,&st,0)<0&&errno==EINTR){}
    if(WIFEXITED(st)) return WEXITSTATUS(st);
    if(WIFSIGNALED(st)) return 128+WTERMSIG(st);
    return 2;
#endif
}

static int wait_exec_silent(char *const argv[]){
#if defined(_WIN32)
    fflush(stdout);fflush(stderr);
    int oldout=_dup(_fileno(stdout)),olderr=_dup(_fileno(stderr));
    int nul=_open("NUL",_O_WRONLY);
    if(oldout<0||olderr<0||nul<0){if(oldout>=0)_close(oldout);if(olderr>=0)_close(olderr);if(nul>=0)_close(nul);return wait_exec(argv);}
    _dup2(nul,_fileno(stdout));_dup2(nul,_fileno(stderr));_close(nul);
    int rc=wait_exec(argv);fflush(stdout);fflush(stderr);
    _dup2(oldout,_fileno(stdout));_dup2(olderr,_fileno(stderr));_close(oldout);_close(olderr);
    return rc;
#else
    pid_t pid=fork();if(pid<0)return 2;
    if(pid==0){
        int fd=open("/dev/null",O_WRONLY);
        if(fd>=0){dup2(fd,STDOUT_FILENO);dup2(fd,STDERR_FILENO);if(fd>STDERR_FILENO)close(fd);}
        execv(argv[0],argv);_exit(127);
    }
    int st=0;while(waitpid(pid,&st,0)<0&&errno==EINTR){}
    if(WIFEXITED(st))return WEXITSTATUS(st);
    if(WIFSIGNALED(st))return 128+WTERMSIG(st);
    return 2;
#endif
}

#include "diagnostics.inc"

static int make_temp_headers(char *templ,size_t cap){
#if defined(_WIN32)
    wchar_t base[MAX_PATH+1],probe[MAX_PATH+1];
    DWORD n=GetTempPathW(MAX_PATH,base);if(!n||n>MAX_PATH){fprintf(stderr,"GetTempPath failed\n");return 1;}
    if(!GetTempFileNameW(base,L"ELC",0,probe)){fprintf(stderr,"GetTempFileName failed\n");return 1;}
    DeleteFileW(probe);
    if(!CreateDirectoryW(probe,NULL)){fprintf(stderr,"CreateDirectory temp failed\n");return 1;}
    char *u8=wide_to_utf8(probe);if(!u8){RemoveDirectoryW(probe);return 1;}
    if(strlen(u8)>=cap){free(u8);RemoveDirectoryW(probe);return 1;}strcpy(templ,u8);free(u8);
#else
    snprintf(templ,cap,"/tmp/ellinika-c-%ld-XXXXXX",os_getpid());
    if(!mkdtemp(templ)){perror("mkdtemp");return 1;}
#endif
    char inc[PATH_MAX];if(snprintf(inc,sizeof(inc),"%s/include",templ)>=(int)sizeof(inc))return 1;
    return export_prefix("include/",inc,true);
}

static void rm_tree(const char *dir){
    for(size_t i=0;i<RESOURCE_COUNT;i++)if(!strncmp(RESOURCES[i].path,"include/",8)){
        char p[PATH_MAX];if(snprintf(p,sizeof(p),"%s/%s",dir,RESOURCES[i].path)<(int)sizeof(p))os_unlink(p);
    }
    char p[PATH_MAX];
    if(snprintf(p,sizeof(p),"%s/include/ellinika-c",dir)<(int)sizeof(p))os_rmdir(p);
    if(snprintf(p,sizeof(p),"%s/include",dir)<(int)sizeof(p))os_rmdir(p);
    os_rmdir(dir);
}

static const char *compiler_std_option(enum CompilerKind kind,const char *cstandard){
    if(cpp_profile(cstandard)){
        if(kind!=COMPILER_MSVC)return cstandard;
        if(!strcmp(cstandard,"c++17"))return "/std:c++17";
        if(!strcmp(cstandard,"c++20"))return "/std:c++20";
        return "/std:c++latest";
    }
    const struct CStandardProfile *profile=find_c_standard_profile(cstandard);if(!profile)return NULL;
    if(kind==COMPILER_MSVC){
        if(!strcmp(profile->key,"c11")) return "/std:c11";
        if(!strcmp(profile->key,"c17")) return "/std:c17";
        if(!strcmp(profile->key,"c23")||!strcmp(profile->key,"c2y")) return "/std:clatest";
        return NULL;
    }
    return profile->gcc_mode;
}

static int compiler_syntax_probe(struct Compiler *cc,const char *cstandard,const char *tmp,const char *name,const char *source){
    char src[PATH_MAX],obj[PATH_MAX];
    if(snprintf(src,sizeof(src),"%s/%s.%s",tmp,name,cpp_profile(cstandard)?"cpp":"c")>=(int)sizeof(src))return 0;
    if(snprintf(obj,sizeof(obj),"%s/%s.obj",tmp,name)>=(int)sizeof(obj))return 0;
    if(write_file(src,source,strlen(source),0644u))return 0;
    int rc=1;
    if(cc->kind==COMPILER_MSVC){
        const char *msstd=compiler_std_option(cc->kind,cstandard);if(!msstd){os_unlink(src);return 0;}
        char objflag[PATH_MAX+8];snprintf(objflag,sizeof(objflag),"/Fo:%s",obj);
        char *args[]={cc->path,"/nologo",(char*)msstd,"/utf-8","/W3","/Zs",src,NULL};
        rc=wait_exec_silent(args);
    }else{
        const char *gnu_std=compiler_std_option(cc->kind,cstandard);if(!gnu_std){os_unlink(src);return 0;}
        char stdflag[40];snprintf(stdflag,sizeof(stdflag),"-std=%s",gnu_std);
        char *args[]={cc->path,stdflag,"-finput-charset=UTF-8","-pedantic-errors","-fsyntax-only",src,NULL};
        rc=wait_exec_silent(args);
    }
    os_unlink(src);os_unlink(obj);return rc==0;
}

static int compile_runtime_probe(struct Compiler *cc,const char *cstandard,const char *tmp,char *exe,size_t exesz){
    char src[PATH_MAX];
    if(snprintf(src,sizeof(src),"%s/host-features.c",tmp)>=(int)sizeof(src))return 0;
#if defined(_WIN32)
    if(snprintf(exe,exesz,"%s/host-features.exe",tmp)>=(int)exesz)return 0;
#else
    if(snprintf(exe,exesz,"%s/host-features",tmp)>=(int)exesz)return 0;
#endif
    const char *code=
        "#include <stdio.h>\n"
        "int main(void){\n"
        "#ifdef __STDC_VERSION__\n"
        " printf(\"__STDC_VERSION__=%ld\\n\",(long)__STDC_VERSION__);\n"
        "#else\n printf(\"__STDC_VERSION__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_HOSTED__\n printf(\"__STDC_HOSTED__=%d\\n\",(int)__STDC_HOSTED__);\n#endif\n"
        "#if defined(__clang__)\n printf(\"compiler=Clang %s\\n\",__clang_version__);\n"
        "#elif defined(__GNUC__)\n printf(\"compiler=GCC %s\\n\",__VERSION__);\n"
        "#elif defined(_MSC_VER)\n printf(\"compiler=MSVC %d\\n\",(int)_MSC_VER);\n"
        "#else\n printf(\"compiler=unknown\\n\");\n#endif\n"
        "#if defined(__GLIBC__)\n printf(\"libc=glibc %d.%d\\n\",__GLIBC__,__GLIBC_MINOR__);\n"
        "#elif defined(_WIN32)\n printf(\"libc=Windows CRT/UCRT family\\n\");\n"
        "#elif defined(__APPLE__)\n printf(\"libc=Apple system libc\\n\");\n"
        "#else\n printf(\"libc=not identified by standard macros\\n\");\n#endif\n"
        "#ifdef __STDC_NO_ATOMICS__\n printf(\"__STDC_NO_ATOMICS__=%d\\n\",(int)__STDC_NO_ATOMICS__);\n#else\n printf(\"__STDC_NO_ATOMICS__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_NO_THREADS__\n printf(\"__STDC_NO_THREADS__=%d\\n\",(int)__STDC_NO_THREADS__);\n#else\n printf(\"__STDC_NO_THREADS__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_NO_COMPLEX__\n printf(\"__STDC_NO_COMPLEX__=%d\\n\",(int)__STDC_NO_COMPLEX__);\n#else\n printf(\"__STDC_NO_COMPLEX__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_NO_VLA__\n printf(\"__STDC_NO_VLA__=%d\\n\",(int)__STDC_NO_VLA__);\n#else\n printf(\"__STDC_NO_VLA__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_IEC_60559_BFP__\n printf(\"__STDC_IEC_60559_BFP__=%ld\\n\",(long)__STDC_IEC_60559_BFP__);\n#else\n printf(\"__STDC_IEC_60559_BFP__=not-defined\\n\");\n#endif\n"
        "#ifdef __STDC_IEC_60559_DFP__\n printf(\"__STDC_IEC_60559_DFP__=%ld\\n\",(long)__STDC_IEC_60559_DFP__);\n#else\n printf(\"__STDC_IEC_60559_DFP__=not-defined\\n\");\n#endif\n"
        " return 0;\n}\n";
    if(write_file(src,code,strlen(code),0644u))return 0;
    int rc=1;
    if(cc->kind==COMPILER_MSVC){
        const char *msstd=compiler_std_option(cc->kind,cstandard);if(!msstd){os_unlink(src);return 0;}
        char outflag[PATH_MAX+8];snprintf(outflag,sizeof(outflag),"/Fe:%s",exe);
        char *args[]={cc->path,"/nologo",(char*)msstd,"/utf-8","/W3",src,outflag,NULL};
        rc=wait_exec_silent(args);
    }else{
        const char *gnu_std=compiler_std_option(cc->kind,cstandard);if(!gnu_std){os_unlink(src);return 0;}
        char stdflag[40];snprintf(stdflag,sizeof(stdflag),"-std=%s",gnu_std);
        char *args[]={cc->path,stdflag,"-finput-charset=UTF-8",src,"-o",exe,NULL};
        rc=wait_exec_silent(args);
    }
    os_unlink(src);return rc==0;
}

struct FeatureProbe { const char *label; const char *code; const char *since; };
struct ProbeResult { char label[96]; char since[32]; int ok; };
struct FeatureMacroValue { char key[80]; char value[256]; };
struct FeatureReport {
    char standard[16];
    struct Compiler compiler;
    int mode_ok;
    struct FeatureMacroValue macros[32]; size_t macro_count;
    struct ProbeResult headers[CPP_HEADER_COUNT]; size_t header_count;
    struct ProbeResult apis[CPP_ALIAS_COUNT]; size_t api_count;
    struct ProbeResult language[32]; size_t language_count;
};

static int wait_exec_capture_stdout(char *const argv[],char **captured,size_t *captured_size){
    if(captured) *captured=NULL;
    if(captured_size) *captured_size=0;
    FILE *tmp=tmpfile();if(!tmp)return wait_exec(argv);fflush(stdout);
#if defined(_WIN32)
    int outfd=_fileno(stdout),tmpfd=_fileno(tmp),saved=_dup(outfd);
    if(saved<0||_dup2(tmpfd,outfd)!=0){if(saved>=0)_close(saved);fclose(tmp);return wait_exec(argv);}
#else
    int outfd=fileno(stdout),tmpfd=fileno(tmp),saved=dup(outfd);
    if(saved<0||dup2(tmpfd,outfd)<0){if(saved>=0)close(saved);fclose(tmp);return wait_exec(argv);}
#endif
    int rc=wait_exec(argv);fflush(stdout);
#if defined(_WIN32)
    _dup2(saved,outfd);_close(saved);
#else
    dup2(saved,outfd);close(saved);
#endif
    if(fseek(tmp,0,SEEK_END)){fclose(tmp);return rc;}long ln=ftell(tmp);if(ln<0){fclose(tmp);return rc;}
    if(fseek(tmp,0,SEEK_SET)){fclose(tmp);return rc;}size_t n=(size_t)ln;char *buf=(char*)malloc(n+1);if(!buf){fclose(tmp);return rc;}
    size_t got=fread(buf,1,n,tmp);fclose(tmp);buf[got]='\0';if(captured)*captured=buf;else free(buf);if(captured_size)*captured_size=got;return rc;
}

static void feature_add_macro(struct FeatureReport *r,const char *key,const char *value){
    if(r->macro_count>=sizeof(r->macros)/sizeof(r->macros[0]))return;
    struct FeatureMacroValue *m=&r->macros[r->macro_count++];snprintf(m->key,sizeof(m->key),"%s",key);snprintf(m->value,sizeof(m->value),"%s",value);
}
static void feature_parse_macros(struct FeatureReport *r,const char *text){
    const char *p=text;
    while(p&&*p){const char *end=strchr(p,'\n');size_t n=end?(size_t)(end-p):strlen(p);const char *eq=memchr(p,'=',n);
        if(eq&&eq>p){char k[80],v[256];size_t kn=(size_t)(eq-p),vn=n-kn-1;if(kn>=sizeof(k))kn=sizeof(k)-1;if(vn>=sizeof(v))vn=sizeof(v)-1;memcpy(k,p,kn);k[kn]='\0';memcpy(v,eq+1,vn);v[vn]='\0';feature_add_macro(r,k,v);}
        if(!end) break;
        p=end+1;
    }
}
static void probe_result_set(struct ProbeResult *p,const char *label,const char *since,int ok){snprintf(p->label,sizeof(p->label),"%s",label);snprintf(p->since,sizeof(p->since),"%s",since?since:"");p->ok=ok;}

static int feature_standard_rank(const char *s){const struct CStandardProfile *p=find_c_standard_profile(s);return p?p->rank:0;}
static int feature_header_since_rank(const char *h){
    if(!strcmp(h,"stdbit.h")||!strcmp(h,"stdckdint.h"))return 123;
    if(!strcmp(h,"stdalign.h")||!strcmp(h,"stdatomic.h")||!strcmp(h,"stdnoreturn.h")||!strcmp(h,"threads.h")||!strcmp(h,"uchar.h"))return 111;
    if(!strcmp(h,"complex.h")||!strcmp(h,"fenv.h")||!strcmp(h,"inttypes.h")||!strcmp(h,"stdbool.h")||!strcmp(h,"stdint.h")||!strcmp(h,"tgmath.h"))return 99;
    if(!strcmp(h,"iso646.h")||!strcmp(h,"wchar.h")||!strcmp(h,"wctype.h"))return 95;
    return 90;
}

#include "cpp_features.inc"

static int build_feature_report(const char *cstandard,struct FeatureReport *r){
    memset(r,0,sizeof(*r));
    if(cstandard && cpp_profile(cstandard))return build_cpp_features(cstandard,r);
    const char *canonical=canonical_c_standard(cstandard&&*cstandard?cstandard:"c23");
    if(!canonical)return 2;
    snprintf(r->standard,sizeof(r->standard),"%s",canonical);
    r->compiler=find_compiler();if(!r->compiler.path)return 2;
    char tmp[PATH_MAX];if(make_temp_headers(tmp,sizeof(tmp))){free(r->compiler.path);r->compiler.path=NULL;return 2;}
    const char *basic="int main(void){return 0;}\n";r->mode_ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,"mode",basic);
    if(r->mode_ok){
        char exe[PATH_MAX];if(compile_runtime_probe(&r->compiler,r->standard,tmp,exe,sizeof(exe))){char *out=NULL;size_t outn=0;char *args[]={exe,NULL};if(wait_exec_capture_stdout(args,&out,&outn)==0&&out)feature_parse_macros(r,out);free(out);os_unlink(exe);}
        int requested_rank=feature_standard_rank(r->standard);
        for(size_t i=0;i<HEADER_AUDIT_COUNT&&r->header_count<sizeof(r->headers)/sizeof(r->headers[0]);i++){
            if(feature_header_since_rank(HEADER_AUDITS[i].header)>requested_rank)continue;
            char code[256],name[32];snprintf(code,sizeof(code),"#include <%s>\nint main(void){return 0;}\n",HEADER_AUDITS[i].header);snprintf(name,sizeof(name),"allhdr%zu",i);
            int ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,name,code);probe_result_set(&r->headers[r->header_count++],HEADER_AUDITS[i].header,"standard header",ok);
        }
        static const struct FeatureProbe apis[]={
          {"atomic_load","#include <stdatomic.h>\nint main(void){atomic_int x=0;return atomic_load(&x);}","C11"},
          {"thrd_t","#include <threads.h>\nint main(void){thrd_t t;(void)t;return 0;}","C11"},
          {"char16_t","#include <uchar.h>\nint main(void){char16_t x=0;(void)x;return 0;}","C11"},
          {"stdc_count_ones","#include <stdbit.h>\nint main(void){return (int)stdc_count_ones(3u);}","C23"},
          {"ckd_add","#include <stdckdint.h>\nint main(void){int r;return ckd_add(&r,1,2);}","C23"},
          {"tgmath sqrt","#include <tgmath.h>\nint main(void){double x=sqrt(4.0);return x==2.0?0:1;}","C99"},
        };
        for(size_t i=0;i<sizeof(apis)/sizeof(apis[0]);i++){if(feature_standard_rank(apis[i].since)>requested_rank)continue;char name[32];snprintf(name,sizeof(name),"api%zu",i);int ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,name,apis[i].code);probe_result_set(&r->apis[r->api_count++],apis[i].label,apis[i].since,ok);}
        if(requested_rank>=feature_standard_rank("C11")){
            for(size_t i=0;i<sizeof(ANNEX_K_NAMES)/sizeof(*ANNEX_K_NAMES);i++){
                char code[256];
                snprintf(code,sizeof(code),
                    "#define __STDC_WANT_LIB_EXT1__ 1\n#include <string.h>\n"
                    "#ifndef __STDC_LIB_EXT1__\n#error Annex K unavailable\n#endif\n"
                    "int main(void){(void)&%s;return 0;}\n",ANNEX_K_NAMES[i]);
                int ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,"annex_k",code);
                probe_result_set(&r->apis[r->api_count++],ANNEX_K_NAMES[i],"C11",ok);
            }
        }
        if(feature_standard_rank(r->standard)>=123){
            static const struct FeatureProbe lang[]={
              {"bool / true / false","int main(void){bool x=true;return x?0:1;}","C23"},
              {"nullptr","int main(void){void *p=nullptr;return p!=0;}","C23"},
              {"typeof","int main(void){int x=1;typeof(x) y=2;return y-x-1;}","C23"},
              {"constexpr","constexpr int x=3; int main(void){return x==3?0:1;}","C23"},
              {"_BitInt","int main(void){_BitInt(17) x=1;return (int)x-1;}","C23"},
              {"thread_local","thread_local int x; int main(void){return x;}","C23"},
              {"static_assert","static_assert(1); int main(void){return 0;}","C23"},
              {"[[noreturn]] attribute","[[noreturn]] void f(void){for(;;){}} int main(void){return 0;}","C23"},
            };
            for(size_t i=0;i<sizeof(lang)/sizeof(lang[0]);i++){char name[32];snprintf(name,sizeof(name),"lang%zu",i);int ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,name,lang[i].code);probe_result_set(&r->language[r->language_count++],lang[i].label,lang[i].since,ok);}
        }
    }
    rm_tree(tmp);return r->mode_ok?0:1;
}
static void feature_report_free(struct FeatureReport *r){free(r->compiler.path);r->compiler.path=NULL;}
static int feature_header_ok(const struct FeatureReport *r,const char *header){for(size_t i=0;i<r->header_count;i++)if(!strcmp(r->headers[i].label,header))return r->headers[i].ok;return -1;}

static void json_puts_escaped(FILE *f,const char *s){fputc('"',f);for(const unsigned char *p=(const unsigned char*)s;*p;p++){unsigned char c=*p;switch(c){case '"':fputs("\\\"",f);break;case '\\':fputs("\\\\",f);break;case '\b':fputs("\\b",f);break;case '\f':fputs("\\f",f);break;case '\n':fputs("\\n",f);break;case '\r':fputs("\\r",f);break;case '\t':fputs("\\t",f);break;default:if(c<0x20)fprintf(f,"\\u%04x",c);else fputc(c,f);}}fputc('"',f);}
static void feature_report_json(FILE *f,const struct FeatureReport *r){
    const struct CStandardProfile *profile=find_c_standard_profile(r->standard);
    const char *backend=compiler_std_option(r->compiler.kind,r->standard);
    fprintf(f,"{\n  \"schema\": 1,\n  \"ellinika_c_version\": ");json_puts_escaped(f,ELLINIKA_VERSION);
    fprintf(f,",\n  \"platform\": ");json_puts_escaped(f,platform_name());fprintf(f,",\n  \"architecture\": ");json_puts_escaped(f,architecture_name());
    fprintf(f,",\n  \"standard_mode\": ");json_puts_escaped(f,r->standard);fprintf(f,",\n  \"compiler\": {\n    \"path\": ");json_puts_escaped(f,r->compiler.path?r->compiler.path:"");
    fprintf(f,",\n    \"style\": ");json_puts_escaped(f,r->compiler.kind==COMPILER_MSVC?"msvc":"gcc-clang");
    fprintf(f,",\n    \"backend_mode\": ");json_puts_escaped(f,backend?backend:"unsupported");
    fprintf(f,",\n    \"profile_kind\": ");json_puts_escaped(f,profile?profile->kind:"published-standard");
    fprintf(f,",\n    \"exact_standard_mode\": %s",(profile?profile->compiler_exact:(r->compiler.kind!=COMPILER_MSVC || strcmp(r->standard,"c++23")))?"true":"false");
    fprintf(f,",\n    \"mode_supported\": %s\n  },\n",r->mode_ok?"true":"false");
    fprintf(f,"  \"implementation\": {\n");for(size_t i=0;i<r->macro_count;i++){fprintf(f,"    ");json_puts_escaped(f,r->macros[i].key);fprintf(f,": ");json_puts_escaped(f,r->macros[i].value);fprintf(f,"%s\n",i+1<r->macro_count?",":"");}fprintf(f,"  },\n");
    fprintf(f,"  \"headers\": {\n");for(size_t i=0;i<r->header_count;i++){fprintf(f,"    ");json_puts_escaped(f,r->headers[i].label);fprintf(f,": %s%s\n",r->headers[i].ok?"true":"false",i+1<r->header_count?",":"");}fprintf(f,"  },\n");
    fprintf(f,"  \"api_probes\": {\n");for(size_t i=0;i<r->api_count;i++){fprintf(f,"    ");json_puts_escaped(f,r->apis[i].label);fprintf(f,": {\"available\": %s, \"since\": ",r->apis[i].ok?"true":"false");json_puts_escaped(f,r->apis[i].since);fprintf(f,"}%s\n",i+1<r->api_count?",":"");}fprintf(f,"  },\n");
    fprintf(f,"  \"language_features\": {\n");for(size_t i=0;i<r->language_count;i++){fprintf(f,"    ");json_puts_escaped(f,r->language[i].label);fprintf(f,": %s%s\n",r->language[i].ok?"true":"false",i+1<r->language_count?",":"");}fprintf(f,"  },\n");
    if(cpp_profile(r->standard)){
        fputs("  \"meaning\": \"C++ header and name lookup probes use the selected CXX mode. A name can be declared without all overloads or link support. Compile and run the complete program to check both.\"\n}\n",f);
        return;
    }
    fprintf(f,"  \"meaning\": \"A true probe means this compiler/header combination accepted the specific test in the selected mode; it is not a claim of complete standards conformance.\"\n}\n");
}
static void feature_report_text(FILE *f,const struct FeatureReport *r){
    const struct CStandardProfile *profile=find_c_standard_profile(r->standard);
    const char *backend=compiler_std_option(r->compiler.kind,r->standard);
    fprintf(f,"Ελληνικά-C host feature detection\nPlatform : %s/%s\nCompiler : %s [%s]\nProfile  : %s (%s)\nBackend  : %s%s\n\n",platform_name(),architecture_name(),r->compiler.path?r->compiler.path:"MISSING",r->compiler.kind==COMPILER_MSVC?"MSVC-style":"GCC/Clang-style",profile?profile->label:r->standard,profile?profile->kind:"published-standard",backend?backend:"unsupported",profile&&!profile->compiler_exact?" [compatibility/draft mapping]":"");
    fprintf(f,"Compiler mode %-7s %s",r->standard,r->mode_ok?"YES":"NO");
    if(profile&&!profile->compiler_exact)fprintf(f,"  [%s via %s]",profile->published?"compatibility":"draft",backend?backend:"unsupported");
    fputc('\n',f);if(!r->mode_ok){fprintf(f,"\nΟ compiler δεν δέχθηκε το ζητούμενο profile/backend mode.\n");return;}
    if(r->macro_count){fprintf(f,"\nCompiler / implementation macros:\n");for(size_t i=0;i<r->macro_count;i++)fprintf(f,"  %s=%s\n",r->macros[i].key,r->macros[i].value);}
    size_t hok=0;for(size_t i=0;i<r->header_count;i++)if(r->headers[i].ok)hok++;fprintf(f,"\nStandard header availability: %zu/%zu\n",hok,r->header_count);for(size_t i=0;i<r->header_count;i++)fprintf(f,"  %-18s %s\n",r->headers[i].label,r->headers[i].ok?"YES":"NO");
    fputs(profile?"\nSelected API compile probes:\n":"\nC++ declarations by name (no linking or overload checks):\n",f);for(size_t i=0;i<r->api_count;i++)fprintf(f,"  %-24s %-3s  [%s]\n",r->apis[i].label,r->apis[i].ok?"YES":"NO",r->apis[i].since);
    if(r->language_count){fprintf(f,"\n%s language compile probes:\n",profile?"C23-known":r->standard);for(size_t i=0;i<r->language_count;i++)fprintf(f,"  %-24s %s\n",r->language[i].label,r->language[i].ok?"YES":"NO");}
    fprintf(f,"\nΣημείωση: YES σημαίνει ότι ο τοπικός compiler/headers δέχθηκαν το συγκεκριμένο probe. Δεν είναι ισχυρισμός πλήρους standards conformance.\n");
}

static int features_cache_path(const char *std,char *out,size_t cap){
    const char *forced=getenv("ELLINIKA_C_CACHE_DIR");if(forced&&*forced){if(mkdir_p(forced))return -1;return snprintf(out,cap,"%s/features-%s.json",forced,std)>=(int)cap?-1:0;}
    char dir[PATH_MAX];
#if defined(_WIN32)
    const char *base=getenv("LOCALAPPDATA");if(!base||!*base)base=getenv("USERPROFILE");if(!base)return -1;if(snprintf(dir,sizeof(dir),"%s/ellinika-c/cache",base)>=(int)sizeof(dir))return -1;
#elif defined(__APPLE__)
    const char *home=getenv("HOME");if(!home)return -1;if(snprintf(dir,sizeof(dir),"%s/Library/Caches/ellinika-c",home)>=(int)sizeof(dir))return -1;
#else
    const char *xdg=getenv("XDG_CACHE_HOME"),*home=getenv("HOME");if(xdg&&*xdg){if(snprintf(dir,sizeof(dir),"%s/ellinika-c",xdg)>=(int)sizeof(dir))return -1;}else{if(!home)return -1;if(snprintf(dir,sizeof(dir),"%s/.cache/ellinika-c",home)>=(int)sizeof(dir))return -1;}
#endif
    if(mkdir_p(dir)) return -1;
    return snprintf(out,cap,"%s/features-%s.json",dir,std)>=(int)cap?-1:0;
}
static int feature_save_json(const char *path,const struct FeatureReport *r){FILE *f=os_fopen(path,"wb");if(!f)return 1;feature_report_json(f,r);if(fclose(f))return 1;return 0;}

static int cmd_features(const char *cstandard,bool json,const char *save_path,bool cache,bool cached){
    if(!cstandard||!*cstandard)cstandard="c23";
    const char *canonical=cpp_profile(cstandard)?cstandard:canonical_c_standard(cstandard);
    if(!canonical){fprintf(stderr,"features: επιτρεπτά profiles: knr, c89, c90, c95, c99, c11, c17, c23, c2y, c++17, c++20, c++23\n");return 2;}
    cstandard=canonical;
    char cache_path[PATH_MAX];if(cached){if(features_cache_path(cstandard,cache_path,sizeof(cache_path))){fprintf(stderr,"features: δεν βρέθηκε cache path.\n");return 2;}size_t n=0;char *buf=read_entire_file(cache_path,&n);if(!buf){fprintf(stderr,"features: δεν υπάρχει cached report: %s\n",cache_path);return 1;}fwrite(buf,1,n,stdout);free(buf);return 0;}
    struct FeatureReport r;int rc=build_feature_report(cstandard,&r);if(!r.compiler.path){fputs(cpp_profile(cstandard)?"features: C++ compiler unavailable or probe setup failed. Check CXX.\n":"Δεν βρέθηκε native C compiler.\n",stderr);return 2;}
    if(json)feature_report_json(stdout,&r);else feature_report_text(stdout,&r);
    if(save_path&&*save_path){if(feature_save_json(save_path,&r)){fprintf(stderr,"features: αποτυχία εγγραφής %s\n",save_path);rc=1;}else fprintf(stderr,"Saved host feature report: %s\n",save_path);}
    if(cache){if(features_cache_path(cstandard,cache_path,sizeof(cache_path))||feature_save_json(cache_path,&r)){fprintf(stderr,"features: αποτυχία cache report.\n");rc=1;}else fprintf(stderr,"Cached host feature report: %s\n",cache_path);}
    feature_report_free(&r);return rc;
}


#include "platform_validate.inc"


struct PortabilityIssue { char code[16]; char severity[16]; char symbol[192]; char message[512]; size_t line; };
struct PortabilityReport { struct PortabilityIssue issues[512]; size_t count; int host_probed; char standard[16]; };
static int c_standard_rank_text(const char *s){return standard_rank_from_text(s);}
static int target_standard_rank(const char *s){const struct CStandardProfile *p=find_c_standard_profile(s);return p?p->rank:0;}
static int entry_newer_than_profile(const struct Entry *e,const char *profile){int er=c_standard_rank_text(e->standard),tr=target_standard_rank(profile);return er&&tr&&er>tr;}
static void portability_add(struct PortabilityReport *r,const char *code,const char *severity,const char *symbol,size_t line,const char *fmt,...){
    if(r->count>=sizeof(r->issues)/sizeof(r->issues[0])) return;
    struct PortabilityIssue *x=&r->issues[r->count++];
    snprintf(x->code,sizeof(x->code),"%s",code);
    snprintf(x->severity,sizeof(x->severity),"%s",severity);
    snprintf(x->symbol,sizeof(x->symbol),"%s",symbol?symbol:"");
    x->line=line; va_list ap; va_start(ap,fmt); vsnprintf(x->message,sizeof(x->message),fmt,ap); va_end(ap);
}
#include "cpp_analysis.inc"
static int portability_header_index(const char *h){for(size_t i=0;i<HEADER_AUDIT_COUNT;i++)if(!strcmp(HEADER_AUDITS[i].header,h))return (int)i;return -1;}
static int build_portability_report(const char *path,const char *cstandard,struct PortabilityReport *out){
    memset(out,0,sizeof(*out));snprintf(out->standard,sizeof(out->standard),"%s",cstandard);size_t len=0;char *src=read_entire_file(path,&len);if(!src)return 2;
    size_t *counts=(size_t*)calloc(ENTRY_COUNT,sizeof(*counts)),*first=(size_t*)calloc(ENTRY_COUNT,sizeof(*first)),*uses=(size_t*)calloc(ENTRY_COUNT,sizeof(*uses));if(!counts||!first||!uses){free(src);free(counts);free(first);free(uses);return 2;}
    struct LiteralUse literals[LITERAL_COUNT]={0};
    scan_alias_tokens(src,len,counts,first,uses,NULL,literals);free(src);
    const struct CStandardProfile *profile=find_c_standard_profile(cstandard);
    for(size_t i=0;i<LITERAL_COUNT;i++)if(literals[i].count){
        const struct LiteralAlias *e=&LITERALS[i];
        if(profile && profile->rank<123 && !strncmp(e->standard,"C23",3))
            portability_add(out,"ELP001","warning",e->name,literals[i].line,"Requires C23 or a compiler extension.");
        if(*e->suffix)
            portability_add(out,"ELP002","warning",e->name,literals[i].line,"Requires decimal floating-point support.");
    }
    struct FeatureReport fr;int frc=build_feature_report(cstandard,&fr);out->host_probed=(frc<=1&&fr.compiler.path&&fr.mode_ok);bool header_reported[128]={0};bool knr_library_noted=false;
    for(size_t i=0;i<ENTRY_COUNT;i++)if(uses[i]){
        const struct Entry *e=&ENTRIES[i];const char *sym=e->greek[0]?e->greek:e->c;
        if(entry_newer_than_profile(e,cstandard))portability_add(out,"ELP001","warning",sym,first[i],"Το `%s` ανήκει σε %s, νεότερο/μη διαθέσιμο στο επιλεγμένο %s profile.",e->c,e->standard,cstandard);
        if(strstr(e->standard,"conditional")||strstr(e->standard,"DFP"))portability_add(out,"ELP002","warning",sym,first[i],"Το `%s` είναι conditional/optional interface (%s). Η ύπαρξή του δεν πρέπει να θεωρείται καθολική.",e->c,e->standard);
        if(!strcmp(cstandard,"knr")&&e->header[0]&&!knr_library_noted){knr_library_noted=true;portability_add(out,"ELP005","note",e->header,first[i],"Το K&R profile είναι pre-standard language compatibility. Δεν υπήρχε ISO K&R standard-library contract· τα header/library symbols ελέγχονται ως host compatibility, όχι ως K&R conformance.");}
        if(!strcmp(cstandard,"c23")&&(strstr(e->standard,"deprecated")||strstr(e->standard,"removed C23")))portability_add(out,"ELP004","note",sym,first[i],"Το `%s` έχει historical status `%s`. Διατηρείται στην αναφορά, αλλά νέο C23 source πρέπει να εξετάζει τη σύγχρονη μορφή.",e->c,e->standard);
        if(out->host_probed&&e->header[0]){int hi=portability_header_index(e->header);if(hi>=0&&!header_reported[hi]&&feature_header_ok(&fr,e->header)==0){header_reported[hi]=true;portability_add(out,"ELP003","warning",e->header,first[i],"Το τοπικό compiler/header environment δεν δέχθηκε `#include <%s>` σε mode %s.",e->header,cstandard);}}
    }
    if(fr.compiler.path) feature_report_free(&fr);
    free(counts); free(first); free(uses);
    return 0;
}
static void portability_text(FILE *f,const char *path,const struct PortabilityReport *r){
    fprintf(f,"Ελληνικά-C portability audit\nSource   : %s\nTarget   : %s\nHost probe: %s\n\n",path,r->standard,r->host_probed?"available":"unavailable; standards-only checks used");
    if(!r->count){fprintf(f,"Δεν βρέθηκαν προβλήματα φορητότητας στα αναγνωρισμένα ονόματα.\n");return;}
    for(size_t i=0;i<r->count;i++){const struct PortabilityIssue *x=&r->issues[i];fprintf(f,"%s %s",x->severity,x->code);if(x->line)fprintf(f,"  line %zu",x->line);if(x->symbol[0])fprintf(f,"  [%s]",x->symbol);fprintf(f,"\n  %s\n\n",x->message);}fprintf(f,"Σύνολο findings: %zu\n",r->count);
}
static void portability_json(FILE *f,const char *path,const struct PortabilityReport *r){
    fprintf(f,"{\n  \"schema\": 1,\n  \"source\": ");json_puts_escaped(f,path);fprintf(f,",\n  \"target_standard\": ");json_puts_escaped(f,r->standard);fprintf(f,",\n  \"host_probed\": %s,\n  \"issues\": [\n",r->host_probed?"true":"false");
    for(size_t i=0;i<r->count;i++){const struct PortabilityIssue *x=&r->issues[i];fprintf(f,"    {\"code\": ");json_puts_escaped(f,x->code);fprintf(f,", \"severity\": ");json_puts_escaped(f,x->severity);fprintf(f,", \"symbol\": ");json_puts_escaped(f,x->symbol);fprintf(f,", \"line\": %zu, \"message\": ",x->line);json_puts_escaped(f,x->message);fprintf(f,"}%s\n",i+1<r->count?",":"");}
    fprintf(f,"  ]\n}\n");
}
static int cmd_portability(const char *path,const char *cstandard,bool json){
    if(!path||os_access(path,4)){fprintf(stderr,"portability: δεν διαβάζεται: %s\n",path?path:"");return 2;}
    struct PortabilityReport r={0};
    if(cpp_source(path) || cpp_profile(cstandard)){
        if(!cpp_profile(cstandard)){
            fputs("portability: C++ — choose c++17, c++20, c++23\n",stderr);
            return 2;
        }
        snprintf(r.standard,sizeof(r.standard),"%s",cstandard);
        if(cpp_source_report(path,&r))return 2;
    }else{
        const char *canonical=canonical_c_standard(cstandard);
        if(!canonical){
            fputs("portability: knr, c89, c90, c95, c99, c11, c17, c23, c2y, c++17, c++20, c++23\n",stderr);
            return 2;
        }
        if(build_portability_report(path,canonical,&r)){
            fprintf(stderr,"portability: αποτυχία ανάλυσης %s\n",path);
            return 2;
        }
    }
    if(json)portability_json(stdout,path,&r);
    else portability_text(stdout,path,&r);
    return r.count?1:0;
}


static const char *source_basename(const char *src){const char *base=src;for(const char *p=src;*p;p++)if(is_sep(*p))base=p+1;return base;}
static void default_output_name(const char *src,char *out,size_t cap){
    snprintf(out,cap,"%s",source_basename(src));char *dot=strrchr(out,'.');if(dot)*dot='\0';
#if defined(_WIN32)
    if(!ends_with_ci(out,".exe"))strncat(out,".exe",cap-strlen(out)-1);
#endif
}

static int needs_historical_bridge(const char *s){const struct CStandardProfile *p=find_c_standard_profile(s);return p&&p->rank<99;}

static void print_exec_argv(FILE *stream,char *const argv[]){
    fputs("+",stream);
    for(size_t i=0;argv[i];i++)fprintf(stream," %s",argv[i]);
    fputc('\n',stream);
    fflush(stream);
}

static int cmd_compile(const char *src,const char *output,bool preprocess,const char *cstandard,bool raw_diagnostics,int forwarded_argc,char **forwarded_argv){
    if(os_access(src,4)){fprintf(stderr,"Δεν υπάρχει ή δεν διαβάζεται: %s\n",src);return 2;}
    if(!cstandard)cstandard=cpp_source(src)?"c++17":"c17";
    bool cpp=cpp_profile(cstandard);
    if(!cpp && (cpp_source(src) || strstr(cstandard,"++"))){
        fprintf(stderr,"C++: επίλεξε / choose --std c++17, c++20, c++23\n");
        return 2;
    }
    if(cpp)raw_diagnostics=true;
    struct Compiler cc=find_driver(cpp);
    if(!cc.path){
        const char *key=cpp?"CXX":"CC",*value=getenv(key);
        if(value && *value){
            fprintf(stderr,"%s=%s: δεν βρέθηκε εκτελέσιμο / compiler not found or not executable\n",key,value);
            return 2;
        }
        if(cpp){
            fprintf(stderr,"Δεν βρέθηκε μεταγλωττιστής C++ / C++ compiler unavailable. Set CXX to a C++ driver (g++, clang++ or cl).\n");
            return 2;
        }
#if defined(_WIN32)
        fprintf(stderr,"Δεν βρέθηκε native C compiler (CC/gcc/clang/cl). Εγκατέστησε MinGW-w64, LLVM/Clang ή Visual Studio Build Tools.\n");
#elif defined(__APPLE__)
        fprintf(stderr,"Δεν βρέθηκε native C compiler (CC/cc/clang). Εγκατέστησε τα Xcode Command Line Tools.\n");
#else
        fprintf(stderr,"Δεν βρέθηκε native C compiler (CC/cc/gcc/clang).\n");
#endif
        return 2;
    }
    char tmp[PATH_MAX];if(make_temp_headers(tmp,sizeof(tmp))){free(cc.path);return 2;}
    char incdir[PATH_MAX*2];
    if(snprintf(incdir,sizeof(incdir),"%s/include",tmp)>=(int)sizeof(incdir)){rm_tree(tmp);free(cc.path);return 2;}
    char default_out[PATH_MAX];
    if(!output){
        default_output_name(src,default_out,sizeof(default_out));
        output=default_out;
        if(!preprocess && !strcmp(output,source_basename(src))){
            fprintf(stderr,"Choose a distinct output file with -o.\n");
            rm_tree(tmp);free(cc.path);return 2;
        }
    }
    const char *canonical=cpp ? cstandard : canonical_c_standard(cstandard);if(!canonical){fprintf(stderr,"Άγνωστο C profile: %s (επιτρεπτά: knr, c89, c90, c95, c99, c11, c17, c23, c2y)\n",cstandard);rm_tree(tmp);free(cc.path);return 2;}cstandard=canonical;
    char bridge_path[PATH_MAX];const char *compile_src=src;
    if(!cpp && needs_historical_bridge(cstandard)){
        if(cc.kind==COMPILER_MSVC){fprintf(stderr,"Ο MSVC-style compiler δεν προσφέρει ακριβές pre-C11 mode για %s. Χρησιμοποίησε GCC/Clang.\n",cstandard);rm_tree(tmp);free(cc.path);return 2;}
        if(build_historical_bridge_source(src,cstandard,tmp,bridge_path,sizeof(bridge_path))){rm_tree(tmp);free(cc.path);return 2;}
        compile_src=bridge_path;
        if(!strcmp(cstandard,"knr"))fprintf(stderr,"INFO K&R: χρησιμοποιείται historical source bridge + GCC/Clang gnu89 compatibility mode· δεν είναι ISO conformance claim.\n");
    }

    size_t cap=(size_t)forwarded_argc+20,n=0;
    char **args=(char**)calloc(cap,sizeof(*args));
    if(!args){rm_tree(tmp);free(cc.path);return 2;}
#define ARG_PUSH(x) do{if(n+1>=cap){free(args);rm_tree(tmp);free(cc.path);return 2;}args[n++]=(char*)(x);}while(0)
    int rc;
    if(cc.kind==COMPILER_MSVC){
        const char *msstd=compiler_std_option(cc.kind,cstandard);
        if(!msstd){fprintf(stderr,"Ο MSVC-style compiler δεν προσφέρει backend mode για %s. Χρησιμοποίησε c11/c17/c23/c2y ή GCC/Clang.\n",cstandard);free(args);rm_tree(tmp);free(cc.path);return 2;}
        char incflag[PATH_MAX*2+4],outflag[PATH_MAX*2+6];snprintf(incflag,sizeof(incflag),"/I%s",incdir);snprintf(outflag,sizeof(outflag),"/Fe:%s",output);
        ARG_PUSH(cc.path);ARG_PUSH("/nologo");ARG_PUSH(msstd);ARG_PUSH("/utf-8");ARG_PUSH(incflag);
        if(cpp){ARG_PUSH("/TP");ARG_PUSH("/EHsc");}
        if(preprocess)ARG_PUSH("/E");else{ARG_PUSH("/W4");ARG_PUSH(outflag);}
        ARG_PUSH(compile_src);for(int i=0;i<forwarded_argc;i++)ARG_PUSH(forwarded_argv[i]);args[n]=NULL;
        print_exec_argv(preprocess?stderr:stdout,args);rc=preprocess?wait_exec(args):wait_exec_with_diagnostic_help(args,raw_diagnostics,src);
    }else{
        const char *gnu_std=compiler_std_option(cc.kind,cstandard);if(!gnu_std){free(args);rm_tree(tmp);free(cc.path);return 2;}
        char incflag[PATH_MAX*2+4],stdflag[40];snprintf(incflag,sizeof(incflag),"-I%s",incdir);snprintf(stdflag,sizeof(stdflag),"-std=%s",gnu_std);
        ARG_PUSH(cc.path);ARG_PUSH(stdflag);ARG_PUSH("-finput-charset=UTF-8");
        if(!preprocess){ARG_PUSH("-Wall");ARG_PUSH("-Wextra");ARG_PUSH("-Wpedantic");}
        ARG_PUSH(incflag);
        if(preprocess)ARG_PUSH("-E");else{ARG_PUSH("-o");ARG_PUSH(output);}
        if(cpp){ARG_PUSH("-x");ARG_PUSH("c++");}
        ARG_PUSH(compile_src);
        if(cpp && forwarded_argc){ARG_PUSH("-x");ARG_PUSH("none");}
        for(int i=0;i<forwarded_argc;i++)ARG_PUSH(forwarded_argv[i]);
        if(!preprocess && !cpp)ARG_PUSH("-lm");
        args[n]=NULL;
        print_exec_argv(preprocess?stderr:stdout,args);rc=preprocess?wait_exec(args):wait_exec_with_diagnostic_help(args,raw_diagnostics,src);
    }
#undef ARG_PUSH
    free(args);rm_tree(tmp);free(cc.path);return rc;
}

static int cmd_doctor(void){
    struct Compiler cc=find_compiler();
    printf("OK   platform           %s/%s\n",platform_name(),architecture_name());
#if defined(__APPLE__)
    printf("OK   packaging          single-file (Apple system-linked; full static linking is unsupported)\n");
#else
    printf("OK   static build flag  %s\n",ELLINIKA_STATIC_BUILD?"yes":"no");
#endif
    printf("OK   embedded entries   %zu\n",ENTRY_COUNT);
    printf("OK   embedded resources %zu\n",RESOURCE_COUNT);
    printf("%s   native C compiler  %s%s\n",cc.path?"OK":"FAIL",cc.path?cc.path:"MISSING",cc.path?(cc.kind==COMPILER_MSVC?" [MSVC-style]":" [GCC/Clang-style]"):"");
    struct Compiler cxx=find_driver(true);
    printf("INFO optional C++       %s\n",cxx.path?cxx.path:"unavailable (set CXX)");
    const char *configured_c=getenv("CC"),*configured_cpp=getenv("CXX");
    if(!cc.path && configured_c && *configured_c)
        printf("FAIL CC=%s is missing or not executable\n",configured_c);
    if(!cxx.path && configured_cpp && *configured_cpp)
        printf("INFO CXX=%s is missing or not executable\n",configured_cpp);
    free(cxx.path);
    printf("OK   HTML generator     embedded (%d pages/assets)\n",HTML_RESOURCE_COUNT);
    printf("OK   man generator      embedded\n");
    printf("OK   header generator   embedded\n");
    printf("OK   project handoff    embedded\n");
    printf("OK   Unicode lint data  %s\n",ELLINIKA_UNICODE_DATA_VERSION);
    printf("INFO host feature audit run: ellinika-c features --std c23\n");
    printf("INFO machine report       run: ellinika-c features --std c23 --json\n");
    printf("INFO portability audit   run: ellinika-c portability ΠΗΓΗ.c --std c17\n");
    printf("INFO source lint         run: ellinika-c lint ΠΗΓΗ.c\n");
    printf("INFO diagnostic help     run: ellinika-c diagnostics --rules\n");
    printf("INFO platform evidence   run: ellinika-c platform validate --json\n");
    printf("INFO community trust     run: ellinika-c docs status / docs verify\n");
    printf("INFO editor packages      run: ellinika-c editor all ./editors\n");
    printf("INFO Vim/Neovim runtime   run: ellinika-c editor test all\n");
    bool ok=cc.path!=NULL;free(cc.path);return ok?0:1;
}

static int app_main(int argc,char **argv){
    if(argc>0)g_program_argv0=argv[0];
    if(argc<2){usage(stdout);return 0;}
    if(!strcmp(argv[1],"--help")||!strcmp(argv[1],"-h")){usage(stdout);return 0;}
    if(!strcmp(argv[1],"--version")){printf("ellinika-c %s (%s/%s)\n",ELLINIKA_VERSION,platform_name(),architecture_name());return 0;}
    const char *cmd=canonical_command(argv[1]);
    if(!cmd){fprintf(stderr,"Άγνωστη εντολή / Unknown command: %s\n",argv[1]);suggest_command(argv[1],stderr);return 2;}
    if(!strcmp(cmd,"literals")){
        if(argc>3){fprintf(stderr,"Usage: ellinika-c literals [NAME]\n");return 2;}
        if(literal_matches(argc>2?argv[2]:NULL,false))return 0;
        fprintf(stderr,"Άγνωστη σταθερά / Unknown literal: %s\n",argv[2]);return 1;
    }
    if(!strcmp(cmd,"cpp") && argc>=3 && longopt_is(argv[2],"header","κεφαλίδα"))
        return cmd_cpp_header(argc,argv);
    if(argc==4 && (!strcmp(cmd,"cpp") || !strcmp(cmd,"show")))
        return cmd_example(!strcmp(cmd,"cpp"),argv[2],argv[3]);
    if(!strcmp(cmd,"cpp")){
        if(argc>3){fprintf(stderr,"Usage: ellinika-c cpp [NAME [--example[=el|en]]]\n");return 2;}
        return cmd_cpp(argc>2?argv[2]:NULL);
    }
    if(!strcmp(cmd,"help")){usage(stdout);return 0;}
    if(!strcmp(cmd,"version")){printf("ellinika-c %s (%s/%s)\n",ELLINIKA_VERSION,platform_name(),architecture_name());return 0;}
    if(!strcmp(cmd,"learn"))return cmd_learn();
    if(!strcmp(cmd,"history"))return cmd_history();
    if(!strcmp(cmd,"standards")){if(argc<3){fprintf(stderr,"standards/πρότυπα: χρειάζεται knr|c89|c90|c95|c99|c11|c17|c23|c2y|c++17|c++20|c++23\n");return 2;}return cmd_standards(argv[2]);}
    if(!strcmp(cmd,"progress"))return cmd_progress();
    if(!strcmp(cmd,"platform")){
        if(argc>=3&&longopt_is(argv[2],"schema","σχήμα"))return print_embedded_text("docs/platform-validation.schema.json");
        if(argc>=3&&(normalized_equal(argv[2],"kit")||normalized_equal(argv[2],"κιτ")))return cmd_platform_kit(argc>=4?argv[3]:"./ellinika-c-platform-kit");
        if(argc>=3&&(normalized_equal(argv[2],"validate")||normalized_equal(argv[2],"επικύρωση"))){
            bool json=false;const char *output=NULL,*text=NULL;
            for(int i=3;i<argc;i++){const char *v=NULL;
                if(longopt_is(argv[i],"json","json"))json=true;
                else if(longopt_is(argv[i],"output","έξοδος")&&!strchr(argv[i],'=')&&i+1<argc)output=argv[++i];
                else if((v=longopt_inline_value(argv[i],"output","έξοδος")))output=v;
                else if(longopt_is(argv[i],"text","κείμενο")&&!strchr(argv[i],'=')&&i+1<argc)text=argv[++i];
                else if((v=longopt_inline_value(argv[i],"text","κείμενο")))text=v;
                else{fprintf(stderr,"platform validate: άγνωστη επιλογή: %s\n",argv[i]);return 2;}
            }
            return cmd_platform_validate(json,output,text);
        }
        return cmd_platform_status();
    }
    if(!strcmp(cmd,"editor")){
        if(argc<3){fprintf(stderr,"editor/επεξεργαστής: χρειάζεται vim|nvim|kate|vscode|sublime|textmate|all [ΚΑΤΑΛΟΓΟΣ] ή test|δοκιμή [vim|nvim|all]\n");return 2;}
        if(normalized_equal(argv[2],"test")||normalized_equal(argv[2],"δοκιμή"))return cmd_editor_test(argc>=4?argv[3]:"all");
        return cmd_editor_export(argv[2],argc>=4?argv[3]:NULL);
    }
    if(!strcmp(cmd,"search"))return cmd_search(argc-2,argv+2);
    if(!strcmp(cmd,"show")){if(argc!=3){fprintf(stderr,"show/δείξε: χρειάζεται όνομα\n");return 2;}return cmd_show(argv[2]);}
    if(!strcmp(cmd,"categories"))return cmd_categories();
    if(!strcmp(cmd,"coverage"))return cmd_coverage();
    if(!strcmp(cmd,"header")){if(argc<3){fprintf(stderr,"header/κεφαλίδα: χρειάζεται όνομα header\n");return 2;}return cmd_header(argv[2]);}
    if(!strcmp(cmd,"list"))return cmd_list(argc>=3?argv[2]:NULL);
    if(!strcmp(cmd,"docs")){
        if(argc>=3&&(longopt_is(argv[2],"schema","σχήμα")||normalized_equal(argv[2],"schema")||normalized_equal(argv[2],"σχήμα")))return print_embedded_text("docs/community.schema.json");
        if(argc>=3&&(normalized_equal(argv[2],"manifest-schema")||normalized_equal(argv[2],"σχήμα-αποθετηρίου")))return print_embedded_text("docs/community-manifest.schema.json");
        if(argc>=3&&(normalized_equal(argv[2],"install")||normalized_equal(argv[2],"εγκατάσταση"))){if(argc<4){fprintf(stderr,"docs install: χρειάζεται FILE.json\n");return 2;}return cmd_docs_install(argv[3]);}
        if(argc>=3&&(normalized_equal(argv[2],"list")||normalized_equal(argv[2],"λίστα")))return cmd_docs_list();
        if(argc>=3&&(normalized_equal(argv[2],"path")||normalized_equal(argv[2],"διαδρομή")))return cmd_docs_path();
        if(argc>=3&&(normalized_equal(argv[2],"status")||normalized_equal(argv[2],"κατάσταση")))return cmd_docs_status();
        if(argc>=3&&(normalized_equal(argv[2],"trust")||normalized_equal(argv[2],"εμπιστοσύνη"))){
            if(argc<4||normalized_equal(argv[3],"status")||normalized_equal(argv[3],"κατάσταση"))return cmd_docs_trust_status();
            if(normalized_equal(argv[3],"pin")||normalized_equal(argv[3],"όρισε")){if(argc<5){fprintf(stderr,"docs trust pin: χρειάζεται FINGERPRINT\n");return 2;}return cmd_docs_trust_pin(argv[4]);}
            if(normalized_equal(argv[3],"clear")||normalized_equal(argv[3],"καθάρισε"))return cmd_docs_trust_clear();
            fprintf(stderr,"docs trust: use status | pin FINGERPRINT | clear\n");return 2;
        }
        if(argc>=3&&(normalized_equal(argv[2],"verify")||normalized_equal(argv[2],"επαλήθευση")))return cmd_docs_verify(argc>=4?argv[3]:NULL);
        if(argc>=3&&(normalized_equal(argv[2],"rehash")||normalized_equal(argv[2],"επανυπολογισμός")))return cmd_docs_rehash(argc>=4?argv[3]:NULL);
        if(argc>=3&&(normalized_equal(argv[2],"hash")||normalized_equal(argv[2],"κατακερματισμός"))){if(argc<4){fprintf(stderr,"docs hash: χρειάζεται FILE\n");return 2;}return cmd_docs_hash(argv[3]);}
        if(argc>=3&&(normalized_equal(argv[2],"update")||normalized_equal(argv[2],"ενημέρωση")))return cmd_docs_update(argc>=4?argv[3]:NULL);
        return cmd_docs(argc>=3?argv[2]:"./ellinika-c-docs");
    }
    if(!strcmp(cmd,"man"))return cmd_man(argc>=3?argv[2]:"./ellinika-c-man");
    if(!strcmp(cmd,"headers"))return cmd_headers(argc>=3?argv[2]:"./ellinika-c-include");
    if(!strcmp(cmd,"project"))return cmd_project(argc>=3?argv[2]:"./ellinika-c-project");
    if(!strcmp(cmd,"export"))return cmd_export(argc>=3?argv[2]:"./ellinika-c-export");
    if(!strcmp(cmd,"catalog"))return cmd_catalog(argc>=3?argv[2]:"-");
    if(!strcmp(cmd,"explain")){if(argc!=3){fprintf(stderr,"explain/εξήγησε: χρειάζεται μία ΠΗΓΗ\n");return 2;}return cpp_source(argv[2])?cpp_source_report(argv[2],NULL):cmd_explain_source(argv[2]);}
    if(!strcmp(cmd,"translate"))return cmd_translate(argc,argv);
    if(!strcmp(cmd,"compile")){
        if(argc<3){fprintf(stderr,"compile/μεταγλώττιση: χρειάζεται ΠΗΓΗ.c ή ΠΗΓΗ.cpp\n");return 2;}
        const char *out=NULL,*std=NULL;bool raw_diagnostics=false,pass_all=false;
        char **forwarded=(char**)calloc((size_t)argc,sizeof(*forwarded));if(!forwarded)return 2;int forwarded_argc=0;
        for(int i=3;i<argc;i++){
            const char *v=NULL;
            if(pass_all){forwarded[forwarded_argc++]=argv[i];continue;}
            if(!strcmp(argv[i],"--")){pass_all=true;continue;}
            if(!strcmp(argv[i],"-o") || (longopt_is(argv[i],"output","έξοδος")&&!strchr(argv[i],'='))){
                if(i+1>=argc){fprintf(stderr,"compile: %s χρειάζεται τιμή\n",argv[i]);free(forwarded);return 2;}out=argv[++i];continue;
            }
            if((v=longopt_inline_value(argv[i],"output","έξοδος"))){out=v;continue;}
            if(longopt_is(argv[i],"std","πρότυπο")&&!strchr(argv[i],'=')){
                if(i+1>=argc){fprintf(stderr,"compile: %s χρειάζεται τιμή\n",argv[i]);free(forwarded);return 2;}std=argv[++i];continue;
            }
            if((v=longopt_inline_value(argv[i],"std","πρότυπο"))){std=v;continue;}
            if(longopt_is(argv[i],"raw-diagnostics","ακατέργαστα-διαγνωστικά")){raw_diagnostics=true;continue;}
            forwarded[forwarded_argc++]=argv[i];
        }
        int rc=cmd_compile(argv[2],out,false,std,raw_diagnostics,forwarded_argc,forwarded);free(forwarded);return rc;
    }
    if(!strcmp(cmd,"preprocess")){
        if(argc<3){fprintf(stderr,"preprocess/προεπεξεργασία: χρειάζεται ΠΗΓΗ.c ή ΠΗΓΗ.cpp\n");return 2;}
        const char *std=NULL;bool pass_all=false;char **forwarded=(char**)calloc((size_t)argc,sizeof(*forwarded));if(!forwarded)return 2;int forwarded_argc=0;
        for(int i=3;i<argc;i++){
            const char *v=NULL;
            if(pass_all){forwarded[forwarded_argc++]=argv[i];continue;}
            if(!strcmp(argv[i],"--")){pass_all=true;continue;}
            if(longopt_is(argv[i],"std","πρότυπο")&&!strchr(argv[i],'=')){
                if(i+1>=argc){fprintf(stderr,"preprocess: %s χρειάζεται τιμή\n",argv[i]);free(forwarded);return 2;}std=argv[++i];continue;
            }
            if((v=longopt_inline_value(argv[i],"std","πρότυπο"))){std=v;continue;}
            forwarded[forwarded_argc++]=argv[i];
        }
        int rc=cmd_compile(argv[2],NULL,true,std,true,forwarded_argc,forwarded);free(forwarded);return rc;
    }
    if(!strcmp(cmd,"lint")){
        if(argc>=3&&(longopt_is(argv[2],"rules","κανόνες")||normalized_equal(argv[2],"rules")||normalized_equal(argv[2],"κανόνες"))){lint_print_rules();return 0;}
        if(argc<3){fprintf(stderr,"lint/έλεγχος: χρειάζεται ΠΗΓΗ ή --rules/--κανόνες\n");return 2;}bool warnings_ok=false;for(int i=3;i<argc;i++){if(longopt_is(argv[i],"warnings-ok","προειδοποιήσεις-εντάξει"))warnings_ok=true;else{fprintf(stderr,"lint: άγνωστη επιλογή: %s\n",argv[i]);return 2;}}return cmd_lint_source(argv[2],warnings_ok);
    }
    if(!strcmp(cmd,"diagnostics")){if(argc<3){fprintf(stderr,"diagnostics/διαγνωστικά: χρειάζεται --rules/--κανόνες ή ΑΡΧΕΙΟ.log\n");return 2;}if(longopt_is(argv[2],"rules","κανόνες")||normalized_equal(argv[2],"rules")||normalized_equal(argv[2],"κανόνες"))return cmd_diagnostics("--rules");return cmd_diagnostics(argv[2]);}
    if(!strcmp(cmd,"features")){
        const char *std="c23",*save=NULL;bool json=false,cache=false,cached=false,schema=false;
        for(int i=2;i<argc;i++){const char *v=NULL;
            if(longopt_is(argv[i],"std","πρότυπο")&&!strchr(argv[i],'=')&&i+1<argc)std=argv[++i];
            else if((v=longopt_inline_value(argv[i],"std","πρότυπο")))std=v;
            else if(longopt_is(argv[i],"json","json"))json=true;
            else if(longopt_is(argv[i],"save","αποθήκευση")&&!strchr(argv[i],'=')&&i+1<argc)save=argv[++i];
            else if((v=longopt_inline_value(argv[i],"save","αποθήκευση")))save=v;
            else if(longopt_is(argv[i],"cache","προσωρινή-αποθήκευση"))cache=true;
            else if(longopt_is(argv[i],"cached","από-προσωρινή-αποθήκευση"))cached=true;
            else if(longopt_is(argv[i],"schema","σχήμα"))schema=true;
            else{fprintf(stderr,"features: άγνωστη επιλογή: %s\n",argv[i]);return 2;}
        }
        if(schema)return print_embedded_text("docs/features.schema.json");
        return cmd_features(std,json,save,cache,cached);
    }
    if(!strcmp(cmd,"portability")){
        if(argc>=3&&longopt_is(argv[2],"schema","σχήμα"))return print_embedded_text("docs/portability.schema.json");
        if(argc<3){fprintf(stderr,"portability/φορητότητα: χρειάζεται ΠΗΓΗ ή --schema/--σχήμα\n");return 2;}const char *std=cpp_source(argv[2])?"c++17":"c17";bool json=false;
        for(int i=3;i<argc;i++){const char *v=NULL;if(longopt_is(argv[i],"std","πρότυπο")&&!strchr(argv[i],'=')&&i+1<argc)std=argv[++i];else if((v=longopt_inline_value(argv[i],"std","πρότυπο")))std=v;else if(longopt_is(argv[i],"json","json"))json=true;else{fprintf(stderr,"portability: άγνωστη επιλογή: %s\n",argv[i]);return 2;}}
        return cmd_portability(argv[2],std,json);
    }
    if(!strcmp(cmd,"doctor"))return cmd_doctor();
    return 2;
}
#if defined(_WIN32)
int wmain(int argc,wchar_t **wargv){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    char **argv=(char**)calloc((size_t)argc+1,sizeof(*argv));
    if(!argv)return 2;
    for(int i=0;i<argc;i++){
        argv[i]=wide_to_utf8(wargv[i]);
        if(!argv[i]){for(int j=0;j<i;j++)free(argv[j]);free(argv);return 2;}
    }
    int rc=app_main(argc,argv);
    for(int i=0;i<argc;i++)free(argv[i]);
    free(argv);
    return rc;
}
#else
int main(int argc,char **argv){return app_main(argc,argv);}
#endif
