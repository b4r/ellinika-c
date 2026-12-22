#include <sstream>
#include <ios>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ s("x 42");
    s.μάσκ_εξρ(τυπ::βκ_ροών::badbit);
    ακ n = 0;
    αν (s >> n) επίστ 1;
    s.καθ_δοχ();
    αν (!s.καλή_ρ()) επίστ 1;
    s.παρ_χρ(1);
    αν (!(s >> n)) επίστ 1;
    s.πρόσθ_κατρ(τυπ::βκ_ροών::failbit);
    αν (!(s.αν_κατρ() & τυπ::βκ_ροών::failbit)) επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
