#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ buf[4]{};
    τυπ::β_ευ_αντ_μν(buf, L"ab", 2);
    τυπ::β_ευ_μετ_μν(buf + 1, buf, 2);
    τυπ::β_ευ_γέμ_μν(buf, L'x', 1);
    τυπ::έξ_κ << (τυπ::β_ευ_συγκ_μν(buf, L"xab", 3) == 0 && τυπ::β_ευ_βρες_μν(buf, L'b', 3) == buf + 2) << '\n';
}
