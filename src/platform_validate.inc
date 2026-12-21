/* Built-in exact-binary/native validation and editor runtime self-tests.
 * This intentionally lives in the executable so a target machine does not need
 * Python merely to produce baseline validation evidence. The Python harness remains
 * available as an independent maintainer cross-check. */

struct NativeValidationTest {
    const char *name;
    int passed;
    char detail[1200];
};

struct NativeValidationReport {
    char generated_utc[40];
    char binary_path[PATH_MAX];
    char binary_sha256[65];
    char host_release[256];
    char *features_json;
    struct NativeValidationTest tests[16];
    size_t test_count;
};

static const char *g_program_argv0 = NULL;

static void native_utc_now(char out[40]){
    time_t now=time(NULL);struct tm *tmv=gmtime(&now);
    if(!tmv){snprintf(out,40,"unknown");return;}
    strftime(out,40,"%Y-%m-%dT%H:%M:%SZ",tmv);
}

static void native_host_release(char *out,size_t cap){
#if defined(_WIN32)
    /* Avoid claiming a potentially virtualized/deprecated Windows version API value. */
    snprintf(out,cap,"Windows (exact release not queried by portable validator)");
#elif defined(__linux__)
    FILE *f=os_fopen("/proc/sys/kernel/osrelease","rb");
    if(f){size_t n=fread(out,1,cap-1,f);fclose(f);while(n&& (out[n-1]=='\n'||out[n-1]=='\r'))n--;out[n]='\0';if(n)return;}
    snprintf(out,cap,"Linux");
#elif defined(__APPLE__)
    snprintf(out,cap,"macOS");
#else
    snprintf(out,cap,"unknown");
#endif
}

static int self_executable_path(char *out,size_t cap){
#if defined(_WIN32)
    wchar_t wbuf[32768];DWORD n=GetModuleFileNameW(NULL,wbuf,(DWORD)(sizeof(wbuf)/sizeof(wbuf[0])));
    if(!n||n>=sizeof(wbuf)/sizeof(wbuf[0]))return -1;
    char *u8=wide_to_utf8(wbuf);if(!u8)return -1;size_t m=strlen(u8);if(m>=cap){free(u8);return -1;}memcpy(out,u8,m+1);free(u8);return 0;
#elif defined(__APPLE__)
    char raw[PATH_MAX],resolved[PATH_MAX];
    uint32_t size=(uint32_t)sizeof(raw);
    if(!_NSGetExecutablePath(raw,&size) && realpath(raw,resolved)){
        size_t len=strlen(resolved);
        if(len>=cap)return -1;
        memcpy(out,resolved,len+1);
        return 0;
    }
#elif defined(__linux__)
    ssize_t n=readlink("/proc/self/exe",out,cap);
    if(n>0 && (size_t)n<cap){out[n]='\0';return 0;}
#endif
    if(g_program_argv0&&*g_program_argv0){
        if(strchr(g_program_argv0,'/')||strchr(g_program_argv0,'\\')){
            size_t n=strlen(g_program_argv0);if(n>=cap)return -1;memcpy(out,g_program_argv0,n+1);return 0;
        }
        char *p=find_in_path(g_program_argv0);if(p){size_t n=strlen(p);if(n<cap){memcpy(out,p,n+1);free(p);return 0;}free(p);}
    }
    return -1;
}

static int native_temp_dir(char *out,size_t cap){
#if defined(_WIN32)
    wchar_t base[MAX_PATH+1],probe[MAX_PATH+1];DWORD n=GetTempPathW(MAX_PATH,base);if(!n||n>MAX_PATH)return -1;
    if(!GetTempFileNameW(base,L"ELV",0,probe))return -1;DeleteFileW(probe);if(!CreateDirectoryW(probe,NULL))return -1;
    char *u8=wide_to_utf8(probe);if(!u8){RemoveDirectoryW(probe);return -1;}size_t m=strlen(u8);if(m>=cap){free(u8);RemoveDirectoryW(probe);return -1;}memcpy(out,u8,m+1);free(u8);return 0;
#else
    if(snprintf(out,cap,"/tmp/ellinika-c-validate-%ld-XXXXXX",os_getpid())>=(int)cap)return -1;
    return mkdtemp(out)?0:-1;
#endif
}

#if defined(_WIN32)
static void native_remove_tree_w(const wchar_t *path){
    wchar_t pattern[32768];if(swprintf(pattern,sizeof(pattern)/sizeof(pattern[0]),L"%ls\\*",path)<0)return;
    WIN32_FIND_DATAW fd;HANDLE h=FindFirstFileW(pattern,&fd);
    if(h!=INVALID_HANDLE_VALUE){
        do{
            if(!wcscmp(fd.cFileName,L".")||!wcscmp(fd.cFileName,L".."))continue;
            wchar_t child[32768];if(swprintf(child,sizeof(child)/sizeof(child[0]),L"%ls\\%ls",path,fd.cFileName)<0)continue;
            if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)native_remove_tree_w(child);else{SetFileAttributesW(child,FILE_ATTRIBUTE_NORMAL);DeleteFileW(child);}
        }while(FindNextFileW(h,&fd));
        FindClose(h);
    }
    SetFileAttributesW(path,FILE_ATTRIBUTE_NORMAL);RemoveDirectoryW(path);
}
#endif
static void native_remove_tree(const char *path){
#if defined(_WIN32)
    wchar_t *w=utf8_to_wide(path);if(w){native_remove_tree_w(w);free(w);}
#else
    DIR *d=opendir(path);if(!d){os_unlink(path);return;}struct dirent *de;
    while((de=readdir(d))){if(!strcmp(de->d_name,".")||!strcmp(de->d_name,".."))continue;char child[PATH_MAX];if(path_join(child,sizeof(child),path,de->d_name))continue;struct stat st;if(lstat(child,&st))continue;if(S_ISDIR(st.st_mode))native_remove_tree(child);else os_unlink(child);}closedir(d);os_rmdir(path);
#endif
}

static int wait_exec_capture_both(char *const argv[],char **captured,size_t *captured_size){
    if(captured)*captured=NULL;
    if(captured_size)*captured_size=0;
    FILE *tmp=tmpfile();if(!tmp)return wait_exec(argv);
    fflush(stdout);fflush(stderr);
#if defined(_WIN32)
    int outfd=_fileno(stdout),errfd=_fileno(stderr),tmpfd=_fileno(tmp),savedout=_dup(outfd),savederr=_dup(errfd);
    if(savedout<0||savederr<0||_dup2(tmpfd,outfd)!=0||_dup2(tmpfd,errfd)!=0){if(savedout>=0)_close(savedout);if(savederr>=0)_close(savederr);fclose(tmp);return wait_exec(argv);}
#else
    int outfd=fileno(stdout),errfd=fileno(stderr),tmpfd=fileno(tmp),savedout=dup(outfd),savederr=dup(errfd);
    if(savedout<0||savederr<0||dup2(tmpfd,outfd)<0||dup2(tmpfd,errfd)<0){if(savedout>=0)close(savedout);if(savederr>=0)close(savederr);fclose(tmp);return wait_exec(argv);}
#endif
    int rc=wait_exec(argv);fflush(stdout);fflush(stderr);
#if defined(_WIN32)
    _dup2(savedout,outfd);_dup2(savederr,errfd);_close(savedout);_close(savederr);
#else
    dup2(savedout,outfd);dup2(savederr,errfd);close(savedout);close(savederr);
#endif
    if(fseek(tmp,0,SEEK_END)){fclose(tmp);return rc;}long ln=ftell(tmp);if(ln<0){fclose(tmp);return rc;}if(fseek(tmp,0,SEEK_SET)){fclose(tmp);return rc;}
    size_t n=(size_t)ln;char *buf=(char*)malloc(n+1);if(!buf){fclose(tmp);return rc;}size_t got=fread(buf,1,n,tmp);fclose(tmp);buf[got]='\0';if(captured)*captured=buf;else free(buf);if(captured_size)*captured_size=got;return rc;
}

static void native_add_test(struct NativeValidationReport *r,const char *name,int passed,const char *detail){
    if(r->test_count>=sizeof(r->tests)/sizeof(r->tests[0]))return;
    struct NativeValidationTest *t=&r->tests[r->test_count++];t->name=name;t->passed=passed;
    if(!detail)detail="";
    size_t dn=strlen(detail);if(dn>=sizeof(t->detail))dn=sizeof(t->detail)-1;
    while(dn>0&&(((unsigned char)detail[dn]&0xC0u)==0x80u))dn--;
    memcpy(t->detail,detail,dn);t->detail[dn]='\0';
}

static int native_run_self(const char *self,char *const extra[],char **text){
    char *argv[16];size_t n=0;argv[n++]=(char*)self;for(size_t i=0;extra&&extra[i]&&n+1<sizeof(argv)/sizeof(argv[0]);i++)argv[n++]=extra[i];argv[n]=NULL;size_t got=0;return wait_exec_capture_both(argv,text,&got);
}

static int vimscript_quote(const char *s,char *out,size_t cap){size_t n=0;if(n+1>=cap)return -1;out[n++]='\'';for(const char *p=s;*p;p++){if(*p=='\''){if(n+2>=cap)return -1;out[n++]='\'';out[n++]='\'';}else{if(n+1>=cap)return -1;out[n++]=*p;}}if(n+2>cap)return -1;out[n++]='\'';out[n]='\0';return 0;}

static int editor_test_one(const char *kind,FILE *out){
    bool nvim=normalized_equal(kind,"nvim");const char *exe_name=nvim?"nvim":"vim";char *exe=find_in_path(exe_name);
    if(!exe){fprintf(out,"%-7s SKIP (not installed)\n",nvim?"Neovim":"Vim");return 77;}
    char tmp[PATH_MAX];if(native_temp_dir(tmp,sizeof(tmp))){fprintf(out,"%-7s FAIL (temp directory)\n",nvim?"Neovim":"Vim");free(exe);return 1;}
    char runtime[PATH_MAX],sample[PATH_MAX],script[PATH_MAX];path_join(runtime,sizeof(runtime),tmp,"runtime");path_join(sample,sizeof(sample),tmp,"sample.ellinika.c");path_join(script,sizeof(script),tmp,"test.vim");
    char *self=NULL;char selfbuf[PATH_MAX];if(!self_executable_path(selfbuf,sizeof(selfbuf)))self=selfbuf;
    int rc=1;if(self){char *args[]={"editor",(char*)(nvim?"nvim":"vim"),runtime,NULL};char *txt=NULL;int erc=native_run_self(self,args,&txt);free(txt);if(erc==0){
        const char *src="#include <ellinika-c/ελληνικά.h>\nακέραιος τιμή = 1;\nαν (τιμή) { επέστρεψε τιμή; }\nελάχιστο_πραγματικών_εκτεταμένης_ακρίβειας\nαρχική_τιμή_ατομικού\n";if(!write_file(sample,src,strlen(src),0644u)){
            char qrt[PATH_MAX*2],qsample[PATH_MAX*2];if(!vimscript_quote(runtime,qrt,sizeof(qrt))&&!vimscript_quote(sample,qsample,sizeof(qsample))){
                char body[PATH_MAX*5];snprintf(body,sizeof(body),
                    "set nomore\nset encoding=utf-8\nexecute 'set runtimepath^=' . fnameescape(%s)\nfiletype plugin indent on\nsyntax on\nexecute 'edit ' . fnameescape(%s)\nif &l:filetype !=# 'ellinika-c' | cquit 21 | endif\nif !exists('b:current_syntax') || b:current_syntax !=# 'ellinika-c' | cquit 22 | endif\nif synIDattr(synID(2,1,1),'name') !=# 'ellinikaCType' | cquit 23 | endif\nif synIDattr(synID(3,1,1),'name') !=# 'ellinikaCConditional' | cquit 24 | endif\nif !&l:cindent | cquit 25 | endif\nif synIDattr(synID(1,11,1),'name') !=# 'ellinikaCHeader' | cquit 26 | endif\nif synIDattr(synID(4,1,1),'name') !=# 'ellinikaCFunction' | cquit 27 | endif\nif synIDattr(synID(5,1,1),'name') !=# 'ellinikaCRemoved' | cquit 28 | endif\nif exists(':EllinikaCStandard') != 2 | cquit 29 | endif\nsilent EllinikaCStandard c17\nif synIDattr(synID(5,1,1),'name') !=# 'ellinikaCDeprecated' | cquit 30 | endif\nsilent EllinikaCStandard c11\nif synIDattr(synID(5,1,1),'name') !=# 'ellinikaCMacro' | cquit 31 | endif\nqall!\n",qrt,qsample);
                if(!write_file(script,body,strlen(body),0644u)){
                    char *capt=NULL;size_t cn=0;
                    if(nvim){char *a[]={exe,"-u","NONE","-n","--headless","-S",script,NULL};rc=wait_exec_capture_both(a,&capt,&cn);}else{char *a[]={exe,"-Nu","NONE","-n","-es","-S",script,NULL};rc=wait_exec_capture_both(a,&capt,&cn);}
                    if(rc==0)fprintf(out,"%-7s PASS (%s)\n",nvim?"Neovim":"Vim",exe);else fprintf(out,"%-7s FAIL (%s) %s\n",nvim?"Neovim":"Vim",exe,capt?capt:"");free(capt);
                }
            }
        }
    }}
    native_remove_tree(tmp);free(exe);return rc;
}

static int cmd_editor_test(const char *which){
    if(!which||normalized_equal(which,"all")||normalized_equal(which,"όλα")){
        int a=editor_test_one("vim",stdout),b=editor_test_one("nvim",stdout);int fail=(a!=0&&a!=77)||(b!=0&&b!=77);if(a==77&&b==77)printf("No Vim/Neovim executable installed; package export is still available.\n");return fail?1:0;
    }
    if(normalized_equal(which,"vim")){int rc=editor_test_one("vim",stdout);return rc==77?2:rc;}
    if(normalized_equal(which,"nvim")){int rc=editor_test_one("nvim",stdout);return rc==77?2:rc;}
    fprintf(stderr,"editor test: use vim, nvim, or all\n");return 2;
}

static int native_path_is_file(const char *path){return os_access(path,4)==0;}

static int build_native_validation(struct NativeValidationReport *r){
    memset(r,0,sizeof(*r));native_utc_now(r->generated_utc);native_host_release(r->host_release,sizeof(r->host_release));
    if(self_executable_path(r->binary_path,sizeof(r->binary_path))||file_sha256_hex(r->binary_path,r->binary_sha256)){native_add_test(r,"exact executable path/hash",0,"could not resolve/hash current executable");return 1;}
    native_add_test(r,"exact executable path/hash",1,r->binary_sha256);
    char *txt=NULL;char *help_args[]={"βοήθεια",NULL};int rc=native_run_self(r->binary_path,help_args,&txt);native_add_test(r,"Greek Unicode command-line arguments",rc==0&&txt&&strstr(txt,"Ελληνικά-C"),txt);free(txt);txt=NULL;
    char *doctor_args[]={"doctor",NULL};rc=native_run_self(r->binary_path,doctor_args,&txt);native_add_test(r,"doctor",rc==0,txt);free(txt);txt=NULL;
    char *feature_args[]={"features","--std","c23","--json",NULL};rc=native_run_self(r->binary_path,feature_args,&txt);int f_ok=rc==0&&txt&&strstr(txt,"\"schema\": 1")&&strstr(txt,"\"headers\"");native_add_test(r,"C23 host feature report JSON",f_ok,txt);if(f_ok)r->features_json=txt;else free(txt);txt=NULL;
    char tmp[PATH_MAX];if(native_temp_dir(tmp,sizeof(tmp))){native_add_test(r,"temporary native validation workspace",0,"could not create temporary directory");return 1;}native_add_test(r,"temporary native validation workspace",1,tmp);
    char src[PATH_MAX],exe[PATH_MAX],docs[PATH_MAX],editor[PATH_MAX],editors[PATH_MAX],project[PATH_MAX];path_join(src,sizeof(src),tmp,"native-smoke.c");
#if defined(_WIN32)
    path_join(exe,sizeof(exe),tmp,"native-smoke.exe");
#else
    path_join(exe,sizeof(exe),tmp,"native-smoke");
#endif
    path_join(docs,sizeof(docs),tmp,"docs");path_join(editor,sizeof(editor),tmp,"vim-runtime");path_join(editors,sizeof(editors),tmp,"editor-packages");path_join(project,sizeof(project),tmp,"project");
    const char *source="#include <ellinika-c/ελληνικά.h>\nακέραιος κύρια(κενό){ εμφάνισε(\"native-platform-ok\\n\"); επέστρεψε 0; }\n";
    if(write_file(src,source,strlen(source),0644u)){native_add_test(r,"write native smoke source",0,"cannot write UTF-8 source");}else{
        char *lint_args[]={"έλεγχος",src,NULL};rc=native_run_self(r->binary_path,lint_args,&txt);native_add_test(r,"Unicode-aware lint on native filesystem",rc==0&&txt&&strstr(txt,"0 error(s), 0 warning(s)"),txt);free(txt);txt=NULL;
        char *compile_args[]={"μεταγλώττιση",src,"--πρότυπο","c17","--έξοδος",exe,NULL};rc=native_run_self(r->binary_path,compile_args,&txt);native_add_test(r,"native compiler bridge using Greek command/options",rc==0,txt);free(txt);txt=NULL;
        if(rc==0){char *ea[]={exe,NULL};size_t n=0;int erc=wait_exec_capture_both(ea,&txt,&n);native_add_test(r,"compiled Ελληνικά-C program executes natively",erc==0&&txt&&strstr(txt,"native-platform-ok"),txt);free(txt);txt=NULL;}else native_add_test(r,"compiled Ελληνικά-C program executes natively",0,"compile step failed");
    }
    char *docs_args[]={"docs",docs,NULL};
    rc=native_run_self(r->binary_path,docs_args,&txt);
    const char *manual_files[]={"index.html","theme.js","en/tools.html","el/tools.html","en/cpp.html","el/cpp.html"};
    char chk[PATH_MAX];int dok=rc==0;
    for(size_t i=0;dok && i<sizeof(manual_files)/sizeof(*manual_files);i++){
        dok=path_join(chk,sizeof(chk),docs,manual_files[i])==0 && native_path_is_file(chk);
    }
    native_add_test(r,"offline HTML documentation export",dok,txt);free(txt);txt=NULL;
    char *editor_args[]={"editor","vim",editor,NULL};rc=native_run_self(r->binary_path,editor_args,&txt);path_join(chk,sizeof(chk),editor,"syntax/ellinika-c.vim");int eok=rc==0&&native_path_is_file(chk);path_join(chk,sizeof(chk),editor,"indent/ellinika-c.vim");eok=eok&&native_path_is_file(chk);path_join(chk,sizeof(chk),editor,"doc/ellinika-c.txt");eok=eok&&native_path_is_file(chk);native_add_test(r,"embedded Vim/Neovim editor package export",eok,txt);free(txt);txt=NULL;
    char *editors_args[]={"editor","all",editors,NULL};rc=native_run_self(r->binary_path,editors_args,&txt);int aok=rc==0;path_join(chk,sizeof(chk),editors,"kate/ellinika-c.xml");aok=aok&&native_path_is_file(chk);path_join(chk,sizeof(chk),editors,"vscode/package.json");aok=aok&&native_path_is_file(chk);path_join(chk,sizeof(chk),editors,"sublime/Ellinika-C/Ellinika-C.sublime-syntax");aok=aok&&native_path_is_file(chk);path_join(chk,sizeof(chk),editors,"textmate/Ellinika-C.tmbundle/info.plist");aok=aok&&native_path_is_file(chk);native_add_test(r,"embedded multi-editor syntax package export",aok,txt);free(txt);txt=NULL;
    char *etest_args[]={"editor","test","all",NULL};rc=native_run_self(r->binary_path,etest_args,&txt);native_add_test(r,"installed Vim/Neovim runtime self-test",rc==0,txt);free(txt);txt=NULL;
    char *project_args[]={"έργο",project,NULL};rc=native_run_self(r->binary_path,project_args,&txt);path_join(chk,sizeof(chk),project,"START-HERE.txt");int pok=rc==0&&native_path_is_file(chk);path_join(chk,sizeof(chk),project,"PROGRESS.md");pok=pok&&native_path_is_file(chk);native_add_test(r,"embedded project-continuity export",pok,txt);free(txt);txt=NULL;
    native_remove_tree(tmp);
    for(size_t i=0;i<r->test_count;i++)if(!r->tests[i].passed)return 1;
    return 0;
}

static void native_validation_json(FILE *f,const struct NativeValidationReport *r){
    fprintf(f,"{\n  \"schema\": 1,\n  \"ellinika_c_version\": ");json_puts_escaped(f,ELLINIKA_VERSION);fprintf(f,",\n  \"generated_utc\": ");json_puts_escaped(f,r->generated_utc);
    fprintf(f,",\n  \"validator\": {\"kind\": \"builtin\", \"command\": \"platform validate\"},\n  \"host\": {\"system\": ");json_puts_escaped(f,platform_name());fprintf(f,", \"release\": ");json_puts_escaped(f,r->host_release);fprintf(f,", \"machine\": ");json_puts_escaped(f,architecture_name());fprintf(f,"},\n  \"binary\": {\"sha256\": ");json_puts_escaped(f,r->binary_sha256);fprintf(f,", \"version_output\": ");char ver[160];snprintf(ver,sizeof(ver),"ellinika-c %s (%s/%s)",ELLINIKA_VERSION,platform_name(),architecture_name());json_puts_escaped(f,ver);fprintf(f,", \"resolved_path\": ");json_puts_escaped(f,r->binary_path);fprintf(f,"},\n  \"features\": ");
    if(r->features_json&&*r->features_json)fputs(r->features_json,f);else fputs("{}",f);
    fprintf(f,",\n  \"tests\": [\n");for(size_t i=0;i<r->test_count;i++){const struct NativeValidationTest *t=&r->tests[i];fprintf(f,"    {\"name\": ");json_puts_escaped(f,t->name);fprintf(f,", \"passed\": %s, \"detail\": ",t->passed?"true":"false");json_puts_escaped(f,t->detail);fprintf(f,"}%s\n",i+1<r->test_count?",":"");}
    int pass=1;for(size_t i=0;i<r->test_count;i++)if(!r->tests[i].passed)pass=0;fprintf(f,"  ],\n  \"passed\": %s\n}\n",pass?"true":"false");
}

static void native_validation_text(FILE *f,const struct NativeValidationReport *r){
    fprintf(f,"Ελληνικά-C native platform validation (built-in)\nGenerated: %s\nVersion: %s\nHost: %s %s / %s\nBinary SHA-256: %s\n\n",r->generated_utc,ELLINIKA_VERSION,platform_name(),r->host_release,architecture_name(),r->binary_sha256);
    int pass=1;for(size_t i=0;i<r->test_count;i++){fprintf(f,"%-4s  %s\n",r->tests[i].passed?"PASS":"FAIL",r->tests[i].name);if(!r->tests[i].passed)pass=0;}fprintf(f,"\nOverall: %s\n\nInterpretation: evidence applies only to this exact executable hash on this native host.\n",pass?"PASS":"FAIL");
}

static int cmd_platform_validate(bool json,const char *output,const char *text){
    struct NativeValidationReport r;int rc=build_native_validation(&r);if(json)native_validation_json(stdout,&r);else native_validation_text(stdout,&r);
    if(output&&*output){FILE *f=os_fopen(output,"wb");if(!f){perror(output);rc=1;}else{native_validation_json(f,&r);if(fclose(f))rc=1;else fprintf(stderr,"Wrote native validation JSON: %s\n",output);}}
    if(text&&*text){FILE *f=os_fopen(text,"wb");if(!f){perror(text);rc=1;}else{native_validation_text(f,&r);if(fclose(f))rc=1;else fprintf(stderr,"Wrote native validation text: %s\n",text);}}
    free(r.features_json);return rc;
}
