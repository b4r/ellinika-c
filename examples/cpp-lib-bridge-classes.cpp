#include <cwctype>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_εχαρ_κατ cls = τυπ::β_ευ_τύπ("digit");
    αν (!cls) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_ευ_είντ(L'7', cls) != 0) << '\n';
}
