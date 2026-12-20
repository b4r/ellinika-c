#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

ακέραιος κύρια(κενό) {
    χαρακτήρας text[μέγεθος(μακρύς) * χαρ_μπιτ + 1];
    γέμ_μν(text, '9', μέγεθος(text) - 1);
    text[μέγεθος(text) - 1] = '\0';
    κωδ_σφ = 0;
    (κενό)κσε_μ(text, ουδέν, 10);
    εμφάνισε_γραμμή(κωδ_σφ == σφάλμα_εύρους ? "range" : "ok");
    επέστρεψε 0;
}
