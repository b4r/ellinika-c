#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{4, 1, 3, 2};
    ακ out[4]{};
    τυπ::πρ_αντ_ταξ_τμ(a, a + 4, out, out + 2);
    τυπ::έξ_κ << (out[1]) << '\n';
}
