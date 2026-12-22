#include <vector>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> v, w;
    v.όρ_περ(2, 20);
    v.αλλ_πληθ(3, 2);
    v.αντλ_περμ(w);
    v.καθ_δοχ();
    w.συρρ();
    αν (w.μέγ_δοχ() < 3) επίστ 1;
    αυτ p = w.δεδ_δοχ();
    τυπ::έξ_κ << p[0] + p[1] + w.στ_θέσ(2) << '\n';
}
