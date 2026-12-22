#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γ_ανκ<χαρ> s0("42");
    τυπ::ευ_ανκ s1(L"42");
    τυπ::έξ_κ << (s0.str() == "42" && s1.str() == L"42") << '\n';
}
