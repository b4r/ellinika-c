#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ εχαρ s[] = L"aba";
    αυτ a = τυπ::β_ευ_βρες_χ(s, L'a');
    αυτ z = τυπ::β_ευ_τελ_χ(s, L'a');
    αυτ mid = τυπ::β_ευ_βρες_κ(s, L"ba");
    τυπ::έξ_κ << (a == s && z == s + 2 && mid == s + 1) << '\n';
}
