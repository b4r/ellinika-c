#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας word[5];
    γέμισε_μνήμη(word, 'A', 4);
    word[4] = '\0';
    εμφάνισε("%s\n", word);
}
