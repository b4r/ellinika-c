#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γ_εντ_κ<χαρ> s0("42");
    τυπ::ευ_εντ_κ s1(L"42");
    τυπ::στ_εντ_κ s2("42");
    τυπ::έξ_κ << (s0.str() == "42" && s1.str() == L"42" && s2.str() == "42") << '\n';
}
