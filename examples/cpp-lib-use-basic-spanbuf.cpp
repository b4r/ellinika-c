#include <spanstream>
#include <span>
#include <ios>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf0[] = "42";
    τυπ::γ_εντ_τμ<χαρ> s0{τυπ::όψη_περ<χαρ>(buf0, 2), τυπ::βκ_ροών::in};
    εχαρ buf1[] = L"42";
    τυπ::ευ_εντ_τμ s1{τυπ::όψη_περ<εχαρ>(buf1, 2), τυπ::βκ_ροών::in};
    χαρ buf2[] = "42";
    τυπ::στ_εντ_τμ s2{τυπ::όψη_περ<χαρ>(buf2, 2), τυπ::βκ_ροών::in};
    τυπ::έξ_κ << (s0.span().size() == 2 && s1.span().size() == 2 && s2.span().size() == 2) << '\n';
}
