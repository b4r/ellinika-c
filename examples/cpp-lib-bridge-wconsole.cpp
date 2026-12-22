#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ ch = τυπ::β_ευ_διάβχ();
    αν (ch == WEOF) επίστ 1;
    αν (τυπ::β_ευ_εμφχ(στατ_μετ<εχαρ>(ch)) == WEOF) επίστ 1;
    τυπ::β_ευ_εμφχ(L'\n');
}
