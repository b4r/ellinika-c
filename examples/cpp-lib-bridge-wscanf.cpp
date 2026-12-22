#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ n{};
    αν (τυπ::β_ευ_διάβ(L"%2d", &n) != 1) επίστ 1;
    τυπ::β_ευ_εμφ(L"%d\n", n);
}
