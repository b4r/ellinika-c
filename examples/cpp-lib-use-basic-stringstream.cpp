#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γ_αρ_κ<χαρ> s0;
    s0 << 42;
    τυπ::ευ_αρ_κ s1;
    s1 << 42;
    τυπ::έξ_κ << (s0.str() == "42" && s1.str() == L"42") << '\n';
}
