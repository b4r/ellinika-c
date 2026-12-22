#include <cwchar>
#include <ctime>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ανάλ_ημ date{};
    date.tm_year = 124;
    date.tm_mday = 1;
    εχαρ text[5]{};
    αν (τυπ::β_ευ_μορφ_χρ(text, 5, L"%Y", &date) != 4) επίστ 1;
    τυπ::έξ_κ << (τυπ::τυπ_ευρ_συγκ(text, L"2024") == 0) << '\n';
}
