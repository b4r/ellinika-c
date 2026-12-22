#include <cwctype>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_εχαρ_μετ map = τυπ::β_ευ_χάρτ("toupper");
    αν (!map) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_ευ_μετ(L'a', map) == L'A') << '\n';
}
