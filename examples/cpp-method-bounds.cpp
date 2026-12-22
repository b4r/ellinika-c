#include <map>
#include <iterator>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::πολχ<ακ, ακ> m{{7, 40}, {7, 2}, {8, 1}};
    αυτ hits = m.θέσ_ισοδ(7);
    αν (hits.first != m.πρ_όρ(7) || hits.second != m.μετά_όρ(7)) επίστ 1;
    αν (m.μετρ_κλ(7) != 2 || m.αναζ_στ(7) == m.περ_δοχ()) επίστ 1;
    ακ sum = 0;
    για (αυτ p = hits.first; p != hits.second; ++p) sum += p->second;
    τυπ::έξ_κ << sum << '\n';
}
