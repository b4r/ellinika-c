/* Compile one translation unit per header. On partial standard libraries,
   isolate missing declarations so other names in the same header still pass. */
static bool cpp_name_in_mode(const struct CppAlias *e,const char *mode){
    return *e->header && atoi(e->standard+3)<=atoi(mode+3);
}

static int cpp_header_probe(struct FeatureReport *r,const char *tmp,const char *header,
                            const size_t *indexes,size_t count){
    /* Keep equal final names such as std::copy and std::ranges::copy
       in separate scopes. Size the buffer for the actual header inventory. */
    size_t capacity=128+strlen(header);
    bool need_algorithm=false;
    for(size_t i=0;i<count;i++){
        const char *target=CPP_ALIASES[indexes[i]].target;
        capacity+=strlen(target)+64;
        if(!strcmp(CPP_ALIASES[indexes[i]].extra_include,"algorithm"))need_algorithm=true;
    }
    char *code=malloc(capacity);
    if(!code){perror("malloc");exit(2);}
    int n=snprintf(code,capacity,"#include <%s>\n%s",header,
                   need_algorithm?"#include <algorithm>\n":"");
    if(n<0 || (size_t)n>=capacity){free(code);return 0;}
    size_t used=(size_t)n;
    for(size_t i=0;i<count;i++){
        n=snprintf(code+used,capacity-used,"namespace probe%zu { using %s; }\n",
                   i,CPP_ALIASES[indexes[i]].target);
        if(n<0 || (size_t)n>=capacity-used){free(code);return 0;}
        used+=(size_t)n;
    }
    int ok=compiler_syntax_probe(&r->compiler,r->standard,tmp,"cpp_header",code);
    free(code);
    return ok;
}

static void cpp_probe_names(struct FeatureReport *r,const char *tmp,const char *header,
                            const size_t *indexes,size_t count,int available,int known_good){
    int ok=known_good || (available && cpp_header_probe(r,tmp,header,indexes,count));
    if(!ok && available && count>1){
        size_t mid=count/2;
        cpp_probe_names(r,tmp,header,indexes,mid,1,0);
        cpp_probe_names(r,tmp,header,indexes+mid,count-mid,1,0);
        return;
    }
    for(size_t i=0;i<count;i++){
        const struct CppAlias *e=&CPP_ALIASES[indexes[i]];
        probe_result_set(&r->apis[r->api_count++],e->target,e->standard,ok);
    }
}

static int build_cpp_features(const char *mode,struct FeatureReport *r){
    r->compiler=find_driver(true);
    if(!r->compiler.path)return 2;
    snprintf(r->standard,sizeof(r->standard),"%s",mode);
    char tmp[PATH_MAX];
    if(make_temp_headers(tmp,sizeof(tmp))){
        free(r->compiler.path);
        r->compiler.path=NULL;
        return 2;
    }
    char code[256];
    const char *level=!strcmp(mode,"c++17")?">= 201703L":!strcmp(mode,"c++20")?">= 202002L":"> 202002L";
    snprintf(code,sizeof(code),"#ifdef _MSVC_LANG\nstatic_assert(_MSVC_LANG %s);\n"
             "#else\nstatic_assert(__cplusplus %s);\n#endif\n",level,level);
    r->mode_ok=compiler_syntax_probe(&r->compiler,mode,tmp,"cpp_mode",code);
    if(!r->mode_ok){rm_tree(tmp);return 1;}
    /* A header may provide only macros, or precede the first mapped
       declaration in it. Test availability independently in both cases. */
    for(size_t i=0;i<CPP_HEADER_COUNT;i++){
        const struct CppHeader *guide=&CPP_HEADERS[i];
        if(atoi(guide->standard+3)>atoi(mode+3))continue;
        size_t ids[CPP_ALIAS_COUNT],n=0;
        for(size_t j=0;j<CPP_ALIAS_COUNT;j++){
            if(!strcmp(guide->name,CPP_ALIASES[j].header) && cpp_name_in_mode(&CPP_ALIASES[j],mode))
                ids[n++]=j;
        }
        int group=cpp_header_probe(r,tmp,guide->name,ids,n);
        int available=group || (n && cpp_header_probe(r,tmp,guide->name,NULL,0));
        probe_result_set(&r->headers[r->header_count++],guide->name,guide->standard,available);
        if(!n)continue;
        if(!group && available && n>1){
            /* The combined probe already failed. Split it without repeating it. */
            size_t mid=n/2;
            cpp_probe_names(r,tmp,guide->name,ids,mid,1,0);
            cpp_probe_names(r,tmp,guide->name,ids+mid,n-mid,1,0);
        }else cpp_probe_names(r,tmp,guide->name,ids,n,group,group);
    }
    static const struct FeatureProbe probes[]={
        {"structured bindings","int f(){int a[]={1,2}; auto [x,y]=a; return x+y;}","C++17"},
        {"if constexpr","int f(){if constexpr(true)return 42; else return 0;}","C++17"},
        {"fold expressions","template<class... T> auto sum(T... x){return (x + ...);}","C++17"},
        {"concepts","template<class T> concept Small = sizeof(T)<=8; static_assert(Small<char>);","C++20"},
        {"consteval","consteval int f(){return 42;} static_assert(f()==42);","C++20"},
        {"char8_t","char8_t x = u8'A';","C++20"},
        {"if consteval","constexpr int f(){if consteval {return 1;} else {return 2;}} static_assert(f()==1);","C++23"},
    };
    for(size_t i=0;i<sizeof(probes)/sizeof(*probes);i++){
        const struct FeatureProbe *p=&probes[i];
        if(atoi(p->since+3)>atoi(mode+3))continue;
        int ok=compiler_syntax_probe(&r->compiler,mode,tmp,"cpp_language",p->code);
        probe_result_set(&r->language[r->language_count++],p->label,p->since,ok);
    }
    rm_tree(tmp);
    return 0;
}
