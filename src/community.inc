/* External community/local documentation layer.
 * Canonical docs remain embedded. Community Git content is rendered only when
 * its repository integrity files verify. Users may additionally pin an exact
 * Git signing fingerprint; once pinned, community packs fail closed unless HEAD
 * carries a cryptographically good signature from that fingerprint. SHA-256
 * proves content consistency; the local signer pin establishes publisher identity. */
static bool ends_json(const char *p){size_t n=strlen(p);return n>=5&&!strcasecmp(p+n-5,".json");}
static int copy_regular_file(const char *src,const char *dst){size_t n=0;char *buf=read_whole_file(src,&n);if(!buf)return -1;int rc=write_file(dst,buf,n,0644u);free(buf);return rc;}


struct CommunitySignature {
    int available;
    char status;
    char fingerprint[256];
    char signer[256];
    char trust[96];
};

static bool safe_trust_token(const char *s){
    if(!s)return false;
    size_t n=strlen(s);
    if(n<8||n>=240)return false;
    for(const unsigned char *p=(const unsigned char*)s;*p;p++)if(isspace(*p)||*p<0x21||*p==0x7f)return false;
    return true;
}
static int trust_pin_path(char *out,size_t cap,const char *root){return path_join(out,cap,root,"trusted-community-fingerprint.txt");}
static int read_trust_pin(const char *root,char *out,size_t cap){
    char path[PATH_MAX];if(trust_pin_path(path,sizeof(path),root))return -1;size_t n=0;char *b=read_whole_file(path,&n);if(!b)return 1;
    while(n&&(b[n-1]=='\n'||b[n-1]=='\r'||isspace((unsigned char)b[n-1])))b[--n]='\0';
    char *start=b;while(*start&&isspace((unsigned char)*start))start++;
    if(!safe_trust_token(start)){free(b);return -1;}snprintf(out,cap,"%s",start);free(b);return 0;
}
static int community_content_matches_head(const char *repo,bool verbose){
    char *git=find_in_path("git");if(!git)return 1;
    char *args[]={git,"-C",(char*)repo,"status","--porcelain=v1","--untracked-files=all","--","community-manifest.json","SHA256SUMS","packs",NULL};
    char *out=NULL;size_t n=0;int rc=wait_exec_capture_stdout(args,&out,&n);free(git);if(rc){free(out);return 1;}
    bool clean=true;if(out){for(size_t i=0;i<n;i++)if(!isspace((unsigned char)out[i])){clean=false;break;}}
    if(verbose&&!clean)fprintf(stderr,"Authenticity: community documentation working tree differs from signed HEAD:\n%s",out?out:"");
    free(out);return clean?0:1;
}

static int community_signature_info(const char *repo,struct CommunitySignature *si){
    memset(si,0,sizeof(*si));char *git=find_in_path("git");if(!git)return 1;
    char *args[]={git,"-C",(char*)repo,"log","-1","--format=%G?;%GF;%GS;%GT","HEAD",NULL};
    char *out=NULL;size_t n=0;int rc=wait_exec_capture_stdout(args,&out,&n);free(git);if(rc||!out){free(out);return 1;}
    while(n&&(out[n-1]=='\n'||out[n-1]=='\r'))out[--n]='\0';
    char *a=out,*b=strchr(a,';');if(!b){free(out);return 1;}*b++='\0';char *c=strchr(b,';');if(!c){free(out);return 1;}*c++='\0';char *d=strchr(c,';');if(!d){free(out);return 1;}*d++='\0';
    si->status=*a?*a:'N';snprintf(si->fingerprint,sizeof(si->fingerprint),"%s",b);snprintf(si->signer,sizeof(si->signer),"%s",c);snprintf(si->trust,sizeof(si->trust),"%s",d);si->available=1;free(out);return 0;
}
/* 0 = pinned signer verified; 1 = no pin configured; 2 = pin/signature failure. */
static int community_authenticate(const char *root,const char *repo,bool verbose,struct CommunitySignature *out_si){
    char pin[256];int pr=read_trust_pin(root,pin,sizeof(pin));if(pr==1){if(verbose)puts("Authenticity: no local signer fingerprint is pinned (integrity-only mode).");return 1;}if(pr){if(verbose)fprintf(stderr,"Authenticity: invalid local signer-pin file.\n");return 2;}
    if(community_content_matches_head(repo,verbose)){if(verbose)fprintf(stderr,"Authenticity: signed HEAD does not exactly match the community documentation working tree.\n");return 2;}
    struct CommunitySignature si;if(community_signature_info(repo,&si)){if(verbose)fprintf(stderr,"Authenticity: cannot read/verify Git HEAD signature.\n");return 2;}
    if(out_si)*out_si=si;
    bool good=(si.status=='G'||si.status=='U')&&si.fingerprint[0]&&!strcasecmp(pin,si.fingerprint);
    if(verbose){printf("Pinned signer: %s\n",pin);printf("HEAD signature: status=%c fingerprint=%s signer=%s trust=%s\n",si.status,si.fingerprint[0]?si.fingerprint:"(none)",si.signer[0]?si.signer:"(unknown)",si.trust[0]?si.trust:"(unknown)");printf("Authenticity: %s\n",good?"TRUSTED PIN MATCH":"NOT TRUSTED");}
    return good?0:2;
}
static int cmd_docs_trust_status(void){
    char root[PATH_MAX],repo[PATH_MAX],pin[256];if(docs_root(root,sizeof(root))||path_join(repo,sizeof(repo),root,"community"))return 1;
    int pr=read_trust_pin(root,pin,sizeof(pin));printf("Documentation root: %s\n",root);printf("Pinned community signer: %s\n",pr==0?pin:"(none)");
    struct CommunitySignature si;if(!community_signature_info(repo,&si))printf("Current HEAD signature: status=%c fingerprint=%s signer=%s trust=%s\n",si.status,si.fingerprint[0]?si.fingerprint:"(none)",si.signer[0]?si.signer:"(unknown)",si.trust[0]?si.trust:"(unknown)");else printf("Current HEAD signature: unavailable / repository absent / unsigned\n");
    if(pr==0){if(os_access(repo,0)!=0){puts("Trust pin stored; community repository is not installed yet. It will be enforced on first update/render.");return 0;}return community_authenticate(root,repo,true,NULL)==0?0:3;}
    puts("Trust mode: integrity-only until a signer fingerprint is pinned.");return 0;
}
static int cmd_docs_trust_pin(const char *fingerprint){
    if(!safe_trust_token(fingerprint)){fprintf(stderr,"docs trust pin: invalid fingerprint/token.\n");return 2;}char root[PATH_MAX],path[PATH_MAX];if(docs_root(root,sizeof(root))||mkdir_p(root)||trust_pin_path(path,sizeof(path),root))return 1;
    char line[320];int n=snprintf(line,sizeof(line),"%s\n",fingerprint);if(n<=0||n>=(int)sizeof(line)||write_file(path,line,(size_t)n,0600u)){fprintf(stderr,"docs trust pin: cannot write %s\n",path);return 1;}printf("Pinned community signing fingerprint: %s\n",fingerprint);return cmd_docs_trust_status();
}
static int cmd_docs_trust_clear(void){char root[PATH_MAX],path[PATH_MAX];if(docs_root(root,sizeof(root))||trust_pin_path(path,sizeof(path),root))return 1;if(os_unlink(path)&&errno!=ENOENT){perror(path);return 1;}puts("Cleared community signer pin; community docs return to integrity-only mode.");return 0;}

typedef int (*JsonFileCallback)(const char*,void*);
static int each_json_in_dir(const char *dir,JsonFileCallback cb,void *ctx){
#if defined(_WIN32)
    char pat[PATH_MAX];if(snprintf(pat,sizeof(pat),"%s/*.json",dir)>=(int)sizeof(pat))return -1;wchar_t *wpat=utf8_to_wide(pat);if(!wpat)return -1;WIN32_FIND_DATAW fd;HANDLE h=FindFirstFileW(wpat,&fd);free(wpat);if(h==INVALID_HANDLE_VALUE)return 0;int rc=0;do{if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)continue;char *name=wide_to_utf8(fd.cFileName);if(!name){rc=-1;break;}char path[PATH_MAX];if(snprintf(path,sizeof(path),"%s/%s",dir,name)>=(int)sizeof(path)){free(name);rc=-1;break;}free(name);if(cb(path,ctx)){rc=-1;break;}}while(FindNextFileW(h,&fd));FindClose(h);return rc;
#else
    DIR *d=opendir(dir);if(!d)return errno==ENOENT?0:-1;int rc=0;struct dirent *e;while((e=readdir(d))){if(e->d_name[0]=='.'||!ends_json(e->d_name))continue;char path[PATH_MAX];if(snprintf(path,sizeof(path),"%s/%s",dir,e->d_name)>=(int)sizeof(path)){rc=-1;break;}if(cb(path,ctx)){rc=-1;break;}}closedir(d);return rc;
#endif
}

static bool is_hex64(const char *s){for(int i=0;i<64;i++)if(!isxdigit((unsigned char)s[i]))return false;return s[64]=='\0';}
static bool safe_pack_name(const char *s){if(!s||!*s||strstr(s,"..")||strchr(s,'\\')||strchr(s,'/')||!ends_json(s))return false;for(const unsigned char *p=(const unsigned char*)s;*p;p++)if(*p<0x20)return false;return true;}
static bool line_list_has(const char *list,const char *name){if(!list)return false;size_t n=strlen(name);const char *p=list;while(*p){const char *e=strchr(p,'\n');size_t m=e?(size_t)(e-p):strlen(p);if(m==n&&!memcmp(p,name,n))return true;if(!e)break;p=e+1;}return false;}
static int line_list_add(char **list,size_t *used,size_t *cap,const char *name){size_t n=strlen(name);if(*used+n+2>*cap){size_t nc=*cap?*cap*2:256;while(nc<*used+n+2)nc*=2;char *q=(char*)realloc(*list,nc);if(!q)return -1;*list=q;*cap=nc;}memcpy(*list+*used,name,n);*used+=n;(*list)[(*used)++]='\n';(*list)[*used]='\0';return 0;}

struct CommunityVerifyExtra { const char *listed; int extras; };
static int community_extra_cb(const char *path,void *ctxv){struct CommunityVerifyExtra *ctx=(struct CommunityVerifyExtra*)ctxv;const char *b=path_basename_simple(path);if(!line_list_has(ctx->listed,b)){fprintf(stderr,"  EXTRA pack not listed in SHA256SUMS: %s\n",b);ctx->extras++;}return 0;}

/* 0 verified, 1 missing/unverified, 2 corrupt/invalid. */
static int community_repo_verify(const char *repo,bool verbose,int *pack_count_out){
    char manifest[PATH_MAX],sums[PATH_MAX],packs[PATH_MAX];if(path_join(manifest,sizeof(manifest),repo,"community-manifest.json")||path_join(sums,sizeof(sums),repo,"SHA256SUMS")||path_join(packs,sizeof(packs),repo,"packs"))return 2;
    size_t mn=0;char *mb=read_whole_file(manifest,&mn);if(!mb){if(verbose)fprintf(stderr,"Community integrity: λείπει community-manifest.json\n");return 1;}bool mj=json_valid_object(mb,mn);free(mb);if(!mj){if(verbose)fprintf(stderr,"Community integrity: μη έγκυρο community-manifest.json\n");return 2;}
    size_t sn=0;char *sb=read_whole_file(sums,&sn);if(!sb){if(verbose)fprintf(stderr,"Community integrity: λείπει SHA256SUMS\n");return 1;}
    char *listed=NULL;size_t used=0,cap=0;int good=0,bad=0;char *p=sb;
    while(*p){char *end=strchr(p,'\n');if(end)*end='\0';size_t l=strlen(p);while(l&&p[l-1]=='\r')p[--l]='\0';if(l&&p[0]!='#'){
            if(l<72||p[64]!=' '||p[65]!=' '||strncmp(p+66,"packs/",6)){if(verbose)fprintf(stderr,"  INVALID SHA256SUMS line: %s\n",p);bad++;}
            else{char hash[65];memcpy(hash,p,64);hash[64]='\0';const char *name=p+72;if(!is_hex64(hash)||!safe_pack_name(name)){if(verbose)fprintf(stderr,"  INVALID pack/hash entry: %s\n",p);bad++;}
                else{if(line_list_add(&listed,&used,&cap,name)){free(listed);free(sb);return 2;}char path[PATH_MAX],actual[65];if(path_join(path,sizeof(path),packs,name)||file_sha256_hex(path,actual)){if(verbose)fprintf(stderr,"  MISSING pack: %s\n",name);bad++;}
                    else{size_t jn=0;char *jb=read_whole_file(path,&jn);bool valid=jb&&json_valid_object(jb,jn);free(jb);if(strcasecmp(hash,actual)){if(verbose)fprintf(stderr,"  HASH mismatch: %s\n",name);bad++;}
                        else if(!valid){if(verbose)fprintf(stderr,"  INVALID JSON pack: %s\n",name);bad++;}
                        else{good++;if(verbose)printf("  OK %-64s %s\n",name,actual);}}}}
        }if(!end)break;p=end+1;
    }
    struct CommunityVerifyExtra ex={listed,0};each_json_in_dir(packs,community_extra_cb,&ex);bad+=ex.extras;free(listed);free(sb);if(pack_count_out)*pack_count_out=good;
    if(!good&&verbose)fprintf(stderr,"Community integrity: δεν υπάρχουν verified packs.\n");
    if(bad||!good)return 2;
    if(verbose)printf("Community integrity: VERIFIED (%d pack%s).\n",good,good==1?"":"s");
    return 0;
}

struct CommunityWriter{FILE *f;bool first;int count;const char *layer;const char *auth;};
static int community_write_one(const char *path,void *ctxv){
    struct CommunityWriter *ctx=(struct CommunityWriter*)ctxv;size_t n=0;char *buf=read_whole_file(path,&n);if(!buf)return 0;
    if(!json_valid_object(buf,n)){fprintf(stderr,"Community docs: αγνοήθηκε μη έγκυρο JSON: %s\n",path);free(buf);return 0;}
    size_t end=n;while(end&&isspace((unsigned char)buf[end-1]))end--;if(!end||buf[end-1]!='}'){free(buf);return 0;}
    size_t first=0;while(first<end&&isspace((unsigned char)buf[first]))first++;bool nonempty=first<end&&buf[first]=='{' && first+1<end;
    size_t q=first+1;while(q<end-1&&isspace((unsigned char)buf[q]))q++;nonempty=q<end-1;
    char hash[65]="";file_sha256_hex(path,hash);
    fprintf(ctx->f,"%s\n",ctx->first?"":",");
    fwrite(buf,1,end-1,ctx->f);
    if(nonempty)fputc(',',ctx->f);
    fprintf(ctx->f,"\n  \"_ellinika_layer\": \"%s\",\n  \"_ellinika_sha256\": \"%s\",\n  \"_ellinika_authenticity\": \"%s\"\n}",ctx->layer?ctx->layer:"external",hash,ctx->auth?ctx->auth:"unspecified");
    if(end<n)fwrite(buf+end,1,n-end,ctx->f);
    ctx->first=false;ctx->count++;free(buf);return 0;
}
static int write_community_js(const char *dest){
    char root[PATH_MAX],local[PATH_MAX],repo[PATH_MAX],repo_packs[PATH_MAX],out[PATH_MAX];if(docs_root(root,sizeof(root)))return 0;
    if(path_join(local,sizeof(local),root,"local")||path_join(repo,sizeof(repo),root,"community")||path_join(repo_packs,sizeof(repo_packs),repo,"packs")||path_join(out,sizeof(out),dest,"community-data.js"))return -1;
    FILE *f=os_fopen(out,"wb");if(!f)return -1;struct CommunityWriter w={f,true,0,"local","local-user-controlled"};fputs("window.ELLINIKA_DOC_PACKS = [\n",f);each_json_in_dir(local,community_write_one,&w);
    int community_count=0;int vr=community_repo_verify(repo,false,&community_count);int ar=vr==0?community_authenticate(root,repo,false,NULL):1;if(vr==0&&ar!=2){w.layer="community";w.auth=ar==0?"pinned-signer":"integrity-only";each_json_in_dir(repo_packs,community_write_one,&w);}else if(os_access(repo,0)==0){if(vr!=0)fprintf(stderr,"Community docs: repository packs skipped because integrity verification did not pass. Run `ellinika-c docs verify`.\n");else fprintf(stderr,"Community docs: repository packs skipped because the pinned publisher signature did not verify. Run `ellinika-c docs trust status`.\n");}
    fputs("\n];\n",f);fclose(f);if(w.count)printf("Loaded %d external documentation pack(s).\n",w.count);return 0;
}
static int cmd_docs_install(const char *src){
    size_t n=0;char *buf=read_whole_file(src,&n);if(!buf){fprintf(stderr,"docs install: cannot read %s\n",src);return 1;}if(!json_valid_object(buf,n)){fprintf(stderr,"docs install: το αρχείο δεν είναι έγκυρο JSON object.\n");free(buf);return 1;}free(buf);
    char root[PATH_MAX],local[PATH_MAX],dst[PATH_MAX];if(docs_root(root,sizeof(root)))return 1;if(path_join(local,sizeof(local),root,"local"))return 1;if(mkdir_p(local))return 1;const char *base=path_basename_simple(src);if(!ends_json(base)){fprintf(stderr,"docs install: αναμένεται .json αρχείο.\n");return 1;}if(path_join(dst,sizeof(dst),local,base))return 1;if(copy_regular_file(src,dst)){fprintf(stderr,"docs install: αποτυχία εγγραφής %s\n",dst);return 1;}char hash[65];if(!file_sha256_hex(dst,hash))printf("Installed local documentation pack: %s\nSHA-256: %s\n",dst,hash);else printf("Installed local documentation pack: %s\n",dst);return 0;
}
static int docs_list_one(const char *path,void *ctx){(void)ctx;char h[65];if(!file_sha256_hex(path,h))printf("  %s\n    sha256 %s\n",path,h);else printf("  %s\n",path);return 0;}
static int cmd_docs_list(void){char root[PATH_MAX],local[PATH_MAX],repo[PATH_MAX],packs[PATH_MAX];if(docs_root(root,sizeof(root)))return 1;printf("Documentation data root: %s\nLocal packs (user-controlled):\n",root);if(path_join(local,sizeof(local),root,"local"))return 1;each_json_in_dir(local,docs_list_one,NULL);printf("Community packs (rendered only after repository integrity verification):\n");if(path_join(repo,sizeof(repo),root,"community")||path_join(packs,sizeof(packs),repo,"packs"))return 1;each_json_in_dir(packs,docs_list_one,NULL);return 0;}
static int cmd_docs_path(void){char root[PATH_MAX];if(docs_root(root,sizeof(root)))return 1;puts(root);return 0;}

struct NameVec{char **v;size_t n,cap;};
static int names_collect_cb(const char *path,void *ctxv){struct NameVec *x=(struct NameVec*)ctxv;const char *b=path_basename_simple(path);if(x->n==x->cap){size_t nc=x->cap?x->cap*2:16;char **nv=(char**)realloc(x->v,nc*sizeof(*nv));if(!nv)return 1;x->v=nv;x->cap=nc;}x->v[x->n]=xstrdup(b);if(!x->v[x->n])return 1;x->n++;return 0;}
static int cmp_cstrp(const void *a,const void *b){const char *const *x=(const char *const*)a,*const *y=(const char *const*)b;return strcmp(*x,*y);}
static void names_free(struct NameVec *x){for(size_t i=0;i<x->n;i++)free(x->v[i]);free(x->v);memset(x,0,sizeof(*x));}
static int cmd_docs_rehash(const char *dir){
    char root[PATH_MAX],repo[PATH_MAX];if(dir&&*dir)snprintf(repo,sizeof(repo),"%s",dir);else{if(docs_root(root,sizeof(root))||path_join(repo,sizeof(repo),root,"community"))return 1;}
    char packs[PATH_MAX],sums[PATH_MAX],manifest[PATH_MAX];if(path_join(packs,sizeof(packs),repo,"packs")||path_join(sums,sizeof(sums),repo,"SHA256SUMS")||path_join(manifest,sizeof(manifest),repo,"community-manifest.json"))return 1;
    struct NameVec names={0};if(each_json_in_dir(packs,names_collect_cb,&names)){names_free(&names);fprintf(stderr,"docs rehash: cannot enumerate %s\n",packs);return 1;}if(!names.n){names_free(&names);fprintf(stderr,"docs rehash: no JSON packs in %s\n",packs);return 1;}qsort(names.v,names.n,sizeof(*names.v),cmp_cstrp);
    FILE *f=os_fopen(sums,"wb");if(!f){names_free(&names);return 1;}for(size_t i=0;i<names.n;i++){char p[PATH_MAX],h[65];if(path_join(p,sizeof(p),packs,names.v[i])||file_sha256_hex(p,h)){fclose(f);names_free(&names);return 1;}fprintf(f,"%s  packs/%s\n",h,names.v[i]);}fclose(f);
    if(os_access(manifest,0)!=0){const char *m="{\n  \"schema\": 1,\n  \"format\": \"ellinika-c-community-repository\",\n  \"revision\": \"unreleased\",\n  \"description\": \"Edit provenance metadata before publishing this community documentation repository.\"\n}\n";if(write_file(manifest,m,strlen(m),0644u)){names_free(&names);return 1;}printf("Created %s\n",manifest);}
    printf("Wrote %s (%zu pack%s).\n",sums,names.n,names.n==1?"":"s");names_free(&names);return community_repo_verify(repo,true,NULL);
}
static int git_read_head(const char *repo,char *out,size_t cap){
    char git[PATH_MAX],head[PATH_MAX];
    if(path_join(git,sizeof(git),repo,".git")||path_join(head,sizeof(head),git,"HEAD"))return -1;
    size_t n=0;char *b=read_whole_file(head,&n);if(!b)return -1;
    while(n&&(b[n-1]=='\n'||b[n-1]=='\r'))b[--n]='\0';
    if(strncmp(b,"ref: ",5)){
        snprintf(out,cap,"%s",b);free(b);return 0;
    }
    char ref[PATH_MAX],rp[PATH_MAX];snprintf(ref,sizeof(ref),"%s",b+5);free(b);
    if(path_join(rp,sizeof(rp),git,ref))return -1;
    b=read_whole_file(rp,&n);
    if(b){while(n&&(b[n-1]=='\n'||b[n-1]=='\r'))b[--n]='\0';snprintf(out,cap,"%s",b);free(b);return 0;}
    char packed[PATH_MAX];if(path_join(packed,sizeof(packed),git,"packed-refs"))return -1;
    size_t pn=0;char *pb=read_whole_file(packed,&pn);if(!pb)return -1;
    char *line=pb;
    while(*line){
        char *e=strchr(line,'\n');if(e)*e='\0';
        char *sp=strchr(line,' ');
        if(sp&&!strcmp(sp+1,ref)){*sp='\0';snprintf(out,cap,"%s",line);free(pb);return 0;}
        if(!e)break;
        line=e+1;
    }
    free(pb);return -1;
}
static int git_origin_url(const char *repo,char *out,size_t cap){char git[PATH_MAX],cfg[PATH_MAX];if(path_join(git,sizeof(git),repo,".git")||path_join(cfg,sizeof(cfg),git,"config"))return -1;size_t n=0;char *b=read_whole_file(cfg,&n);if(!b)return -1;bool origin=false;char *line=b;while(*line){char *e=strchr(line,'\n');if(e)*e='\0';while(*line==' '||*line=='\t')line++;if(*line=='[')origin=strstr(line,"remote \"origin\"")!=NULL;else if(origin&&!strncmp(line,"url",3)){char *eq=strchr(line,'=');if(eq){eq++;while(*eq==' '||*eq=='\t')eq++;snprintf(out,cap,"%s",eq);free(b);return 0;}}if(!e)break;line=e+1;}free(b);return -1;}
static int cmd_docs_hash(const char *path){char h[65];if(file_sha256_hex(path,h)){fprintf(stderr,"docs hash: cannot read %s\n",path);return 1;}printf("%s  %s\n",h,path);return 0;}
static int cmd_docs_verify(const char *dir){
    char root[PATH_MAX],repo[PATH_MAX];if(docs_root(root,sizeof(root)))return 1;if(dir&&*dir)snprintf(repo,sizeof(repo),"%s",dir);else if(path_join(repo,sizeof(repo),root,"community"))return 1;
    printf("Verifying community documentation repository: %s\n",repo);int count=0;int rc=community_repo_verify(repo,true,&count);if(rc)return rc;
    printf("Integrity layer: SHA-256 content consistency verified.\n");int ar=community_authenticate(root,repo,true,NULL);if(ar==2)return 3;if(ar==1)puts("Authenticity layer: no signer pin configured; publisher identity is not enforced.");return 0;
}
static int cmd_docs_status(void){
    char root[PATH_MAX],repo[PATH_MAX],gitdir[PATH_MAX];if(docs_root(root,sizeof(root))||path_join(repo,sizeof(repo),root,"community")||path_join(gitdir,sizeof(gitdir),repo,".git"))return 1;printf("Documentation root: %s\n",root);char url[PATH_MAX],commit[128];if(!git_origin_url(repo,url,sizeof(url)))printf("Community origin: %s\n",url);else printf("Community origin: (not configured)\n");if(!git_read_head(repo,commit,sizeof(commit)))printf("Community commit: %s\n",commit);else printf("Community commit: (unknown)\n");int count=0,vr=community_repo_verify(repo,false,&count);printf("Integrity: %s%s\n",vr==0?"VERIFIED":"NOT VERIFIED",vr==0?" (SHA-256 manifest matches)":"");if(vr==0)printf("Verified community packs: %d\n",count);
    char pin[256];int pr=read_trust_pin(root,pin,sizeof(pin));printf("Pinned signer fingerprint: %s\n",pr==0?pin:"(none)");struct CommunitySignature si;if(!community_signature_info(repo,&si))printf("Git HEAD signature: status=%c fingerprint=%s signer=%s trust=%s\n",si.status,si.fingerprint[0]?si.fingerprint:"(none)",si.signer[0]?si.signer:"(unknown)",si.trust[0]?si.trust:"(unknown)");else printf("Git HEAD signature: unavailable / unsigned / verifier unavailable\n");if(pr==0){int ar=community_authenticate(root,repo,false,NULL);printf("Publisher authenticity: %s\n",ar==0?"TRUSTED PIN MATCH":"NOT TRUSTED — community packs will not render");}else puts("Publisher authenticity: not enforced (integrity-only mode).");
    puts("Trust note: SHA-256 checks content consistency. A pinned signer fingerprint binds accepted community updates to a publisher key.");return 0;
}
static int cmd_docs_update(const char *url){
    char root[PATH_MAX],repo[PATH_MAX],gitdir[PATH_MAX];if(docs_root(root,sizeof(root)))return 1;if(mkdir_p(root))return 1;if(path_join(repo,sizeof(repo),root,"community")||path_join(gitdir,sizeof(gitdir),repo,".git"))return 1;char *git=find_in_path("git");if(!git){fprintf(stderr,"docs update: git not found in PATH.\n");return 127;}int rc;
    if(!os_access(gitdir,0)){char *args[]={git,"-C",repo,"pull","--ff-only",NULL};printf("Updating community documentation repository...\n");rc=wait_exec(args);}
    else{if(!url||!*url){free(git);fprintf(stderr,"docs update: δεν υπάρχει community repo ακόμη. Δώσε Git URL την πρώτη φορά.\n");return 2;}char *args[]={git,"clone","--depth","1",(char*)url,repo,NULL};printf("Cloning community documentation repository...\n");rc=wait_exec(args);}free(git);
    if(rc)return rc;
    puts("Verifying updated community documentation before it can be rendered...");
    rc=community_repo_verify(repo,true,NULL);
    if(rc){fprintf(stderr,"Community repository updated, but its packs are DISABLED because integrity verification failed.\nRun `ellinika-c docs rehash REPO` only if you are the repository maintainer; users should not rehash untrusted downloads.\n");return 3;}
    int ar=community_authenticate(root,repo,true,NULL);if(ar==2){fprintf(stderr,"Community repository updated, but its packs are DISABLED because the pinned publisher signature did not match.\n");return 4;}if(ar==1)puts("Publisher authenticity is not pinned; update accepted in integrity-only mode.");return 0;
}

