#include <ostream>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    std::wstringstream buf0(L"42");
    τυπ::ευ_εξρ& s0 = buf0;
    s0 << 24;
    τυπ::αμφ_ροή buf1("42");
    τυπ::στ_εξρ& s1 = buf1;
    s1 << 24;
    τυπ::έξ_κ << (buf0.str() == L"24" && buf1.str() == "24") << '\n';
}
