/* Lexical C++ analysis shares the translator's handling of comments, headers,
   raw strings, macro bodies and namespace qualification. A bare English name
   such as "vector" might belong to the program. Only match std members when
   qualified, or when written as a Greek alias (which expands to std::...). */
static int cpp_source_report(const char *path,struct PortabilityReport *report){
    struct TrSource src={0};
    src.cpp=true;
    char *text=read_entire_file(path,&src.len);
    src.s=text;
    if(!text || memchr(text,0,src.len) || !tr_lex(&src)){
        fprintf(stderr,"C++: cannot scan source / αδυναμία ανάλυσης: %s\n",path);
        free(src.tokens);
        free(text);
        return 2;
    }
    size_t count[CPP_ALIAS_COUNT]={0},first[CPP_ALIAS_COUNT]={0};
    size_t calls[CPP_METHOD_COUNT]={0},call_first[CPP_METHOD_COUNT]={0};
    struct LiteralUse literals[LITERAL_COUNT]={0};
    size_t pos=0,line=1;
    for(size_t i=0;i<src.count;i++){
        const struct TrToken *t=&src.tokens[i];
        if(t->kind!=TR_WORD)continue;
        while(pos<t->start)if(text[pos++]=='\n')line++;
        size_t end=tr_literal_use(&src,t,NULL,literals,line);
        if(end){
            while(i+1<src.count && src.tokens[i+1].start<end)i++;
            continue;
        }
        const char *p=text+t->start;
        size_t n=t->end-t->start;
        /* A method example's mode says nothing about the type of this
           receiver. Only explain explicit Greek calls, never infer a warning. */
        bool greek=token_has_nonascii(p,n);
        if(!report && greek && src.method_header && i>=src.method_start &&
           tr_member_object(&src,i)!=src.count){
            const struct CppMethod *method=tr_lookup_method(&src,i,false);
            if(method){
                size_t id=(size_t)(method-CPP_METHODS);
                if(!calls[id]++)call_first[id]=line;
                continue;
            }
        }
        const struct CppAlias *e=tr_cpp_alias(p,n,greek,tr_cpp_qualified(&src,i));
        if(!e)e=tr_cpp_nested(&src,i);
        if(!e)continue;
        size_t index=(size_t)(e-CPP_ALIASES);
        if(!count[index]++)first[index]=line;
    }
    free(src.tokens);
    free(text);
    if(!report)printf("Ελληνικά-C++ — %s\n\n",path);
    size_t found=0;
    for(size_t i=0;i<CPP_ALIAS_COUNT;i++){
        if(!count[i])continue;
        const struct CppAlias *e=&CPP_ALIASES[i];
        if(report){
            if(atoi(e->standard+3)>atoi(report->standard+3))
                portability_add(report,"ELP001","warning",e->target,first[i],
                                "Requires %s or later / Απαιτεί %s ή νεότερη έκδοση.",
                                e->standard,e->standard);
            continue;
        }
        printf("%s",e->name);
        if(*e->short_name)printf(" / %s",e->short_name);
        printf(" -> %s  [%s]",e->target,e->standard);
        if(*e->header)printf(" <%s>",e->header);
        printf("  line %zu / γραμμή %zu  x%zu\n",first[i],first[i],count[i]);
        if(*e->summary_el)printf("  %s\n",e->summary_el);
        if(*e->summary_en)printf("  %s\n",e->summary_en);
        found++;
    }
    if(report)return 0;
    for(size_t i=0;i<CPP_METHOD_COUNT;i++)if(calls[i]){
        print_cpp_method(&CPP_METHODS[i],true,call_first[i],calls[i]);
        found++;
    }
    for(size_t i=0;i<LITERAL_COUNT;i++)if(literals[i].count){
        printf("γραμμή %zu  x%zu  ",literals[i].line,literals[i].count);
        print_literal(&LITERALS[i]);
        found++;
    }
    printf("\nDistinct names / Διαφορετικά ονόματα: %zu\n",found);
    return 0;
}
