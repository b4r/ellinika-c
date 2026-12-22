#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ dst[3]{};
    τυπ::β_αντ_κ(dst, "4");
    τυπ::β_έν_κ(dst, "2");
    τυπ::έξ_κ << (τυπ::τυπ_συγκ(dst, "42") == 0) << '\n';
}
