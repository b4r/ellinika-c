#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας out[5];
    χαρακτήρας input[6];
    ευμετάβλητος τύπος_μεγέθους n = 5;
    αντίγραψε_μνήμη(input, "hello", n + 1);
    ακέραιος needed = μορφοποίησε_ασφαλώς(out, μέγεθος out, "%s", input);
    εμφάνισε("%s %d\n", out, needed);
}
