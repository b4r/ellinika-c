#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ dst[4]{};
    τυπ::β_αντ_κν(dst, "ab", 3);
    τυπ::β_έν_κν(dst, "cd", 1);
    τυπ::έξ_κ << (τυπ::β_συγκ_κν(dst, "abc", 3) == 0 && dst[3] == 0) << '\n';
}
