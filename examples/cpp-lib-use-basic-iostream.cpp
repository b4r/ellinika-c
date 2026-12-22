#include <istream>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμφ_ροή buf0("42");
    τυπ::γ_αμφρ<χαρ>& s0 = buf0;
    ακ n0{};
    s0 >> n0;
    std::wstringstream buf1(L"42");
    τυπ::ευ_αμφρ& s1 = buf1;
    ακ n1{};
    s1 >> n1;
    τυπ::αμφ_ροή buf2("42");
    τυπ::στ_αμφρ& s2 = buf2;
    ακ n2{};
    s2 >> n2;
    τυπ::έξ_κ << (n0 == 42 && n1 == 42 && n2 == 42) << '\n';
}
