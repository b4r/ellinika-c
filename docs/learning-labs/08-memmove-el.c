#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας text[8] = "abcde";
    μετακίνησε_μνήμη(text + 1, text, 6);
    εμφάνισε("%s\n", text);
}
