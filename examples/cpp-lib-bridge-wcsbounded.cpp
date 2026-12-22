#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ dst[4]{};
    τυπ::β_ευ_αντ_κν(dst, L"ab", 3);
    τυπ::β_ευ_έν_κν(dst, L"cd", 1);
    τυπ::έξ_κ << (τυπ::β_ευ_συγκ_κν(dst, L"abc", 3) == 0 && dst[3] == 0) << '\n';
}
