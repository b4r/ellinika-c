#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ text[3]{};
    αν (τυπ::β_ευ_μορφ_κ(text, 3, L"%d", 42) != 2) επίστ 1;
    ακ n{};
    αν (τυπ::β_ευ_διάβ_κ(text, L"%2d", &n) != 1) επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
