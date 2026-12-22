#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ dst[3]{};
    τυπ::β_ευ_αντ_κ(dst, L"4");
    τυπ::β_ευ_έν_κ(dst, L"2");
    τυπ::έξ_κ << (τυπ::τυπ_ευρ_συγκ(dst, L"42") == 0) << '\n';
}
