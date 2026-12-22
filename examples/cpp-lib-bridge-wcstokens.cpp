#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ s[] = L"a,42";
    εχαρ* state = κεν_δ;
    αυτ first = τυπ::β_ευ_τεμ_κ(s, L",", &state);
    αυτ next = τυπ::β_ευ_τεμ_κ(κεν_δ, L",", &state);
    τυπ::έξ_κ << (first && next && τυπ::τυπ_ευρ_συγκ(next, L"42") == 0) << '\n';
}
