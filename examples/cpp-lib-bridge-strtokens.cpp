#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ s[] = "a,42";
    αυτ first = τυπ::β_τεμ_κ(s, ",");
    αυτ next = τυπ::β_τεμ_κ(κεν_δ, ",");
    τυπ::έξ_κ << (first && next && τυπ::τυπ_συγκ(next, "42") == 0) << '\n';
}
