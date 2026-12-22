#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 3};
    ακ b[]{2, 4};
    ακ out[4]{};
    τυπ::συγχ_ταξ(a, a + 2, b, b + 2, out);
    τυπ::έξ_κ << (out[2]) << '\n';
}
