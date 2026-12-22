#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifdef __has_embed
#if __has_embed("data.bin") == __STDC_EMBED_FOUND__
#define DEMO_DATA 1
#endif
#endif
#ifdef DEMO_DATA
    στατικός const απρόσημος χαρακτήρας bytes[] = {
#embed "data.bin"
    };
    εμφάνισε("%zu\n", μέγεθος bytes);
#else
    εμφάνισε_γραμμή("no data");
#endif
    επέστρεψε 0;
}
