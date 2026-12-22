#include <sstream>
#include <ios>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::κείμ_εξ s;
    αυτ saved = s.σημ_μορρ();
    s.εν_σημρ(τυπ::βκ_ροών::fixed, τυπ::βκ_ροών::floatfield);
    s.εν_σημρ(τυπ::βκ_ροών::showpos);
    s.ακρ_ροής(1);
    s.πλ_πεδρ(6);
    s.γέμ_δοχ('.');
    s << 42.0 << ' ';
    s.ακ_σημρ(τυπ::βκ_ροών::showpos);
    s << 42.0;
    s.σημ_μορρ(saved);
    τυπ::έξ_κ << s.κείμ_ρ() << '\n';
}
