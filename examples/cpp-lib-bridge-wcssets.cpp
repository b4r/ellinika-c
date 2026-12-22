#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ εχαρ s[] = L"ab,42";
    αυτ n = τυπ::β_ευ_μήκ_προθ(s, L"abc");
    αυτ pos = τυπ::β_ευ_μήκ_εκτός(s, L",:");
    τυπ::έξ_κ << (n == 2 && pos == 2 && τυπ::β_ευ_βρες_χσ(s, L",:") == s + pos) << '\n';
}
