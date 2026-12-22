#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ s[] = "ab,42";
    αυτ n = τυπ::β_μήκ_προθ(s, "abc");
    αυτ pos = τυπ::β_μήκ_εκτός(s, ",:");
    τυπ::έξ_κ << (n == 2 && pos == 2 && τυπ::β_βρες_χσ(s, ",:") == s + pos) << '\n';
}
