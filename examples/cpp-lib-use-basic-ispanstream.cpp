#include <spanstream>
#include <span>
#include <ios>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf0[] = "42";
    τυπ::γ_αντμ<χαρ> s0{τυπ::όψη_περ<χαρ>(buf0, 2)};
    ακ n0{};
    s0 >> n0;
    εχαρ buf1[] = L"42";
    τυπ::ευ_αντμ s1{τυπ::όψη_περ<εχαρ>(buf1, 2)};
    ακ n1{};
    s1 >> n1;
    τυπ::έξ_κ << (n0 == 42 && n1 == 42) << '\n';
}
