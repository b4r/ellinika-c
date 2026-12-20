#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <errno.h>
#include <wchar.h>

ακέραιος κύρια(κενό) {
    κατ_πολ state = {0};
    κωδ_σφ = 0;
    τύπ_μεγ πλήθος = πβρ_ευ(ουδέν, "\xff", 1, &state);
    αν (πλήθος == (τύπ_μεγ)-1 && κωδ_σφ == σφάλμα_κωδικοποίησης)
        εμφάνισε_γραμμή("invalid");
    αλλιώς
        εμφάνισε_γραμμή("accepted or incomplete");
    επέστρεψε 0;
}
