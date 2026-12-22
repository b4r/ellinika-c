#include <spanstream>
#include <span>
#include <ios>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf0[] = "42";
    τυπ::γ_γρτμ<χαρ> s0{τυπ::όψη_περ<χαρ>(buf0, 2)};
    s0 << 24;
    εχαρ buf1[] = L"42";
    τυπ::ευ_γρτμ s1{τυπ::όψη_περ<εχαρ>(buf1, 2)};
    s1 << 24;
    τυπ::έξ_κ << (s0.good() && buf0[0] == '2' && s1.good() && buf1[0] == L'2') << '\n';
}
