#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ s[] = "aba";
    αυτ a = τυπ::β_βρες_χ(s, 'a');
    αυτ z = τυπ::β_τελ_χ(s, 'a');
    αυτ mid = τυπ::β_βρες_κ(s, "ba");
    τυπ::έξ_κ << (a == s && z == s + 2 && mid == s + 1) << '\n';
}
