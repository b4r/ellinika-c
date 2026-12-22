#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::αμφ_ροή s;
    s.κείμ_ρ("40");
    s.μετ_θγρ(1);
    s.εισ_χαρρ('2');
    αν (s.θ_γρρ() != 2) επίστ 1;
    s.μετ_θαν(0);
    αν (s.θ_ανρ() != 0) επίστ 1;
    ακ n = 0;
    αν (!(s >> n)) επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
