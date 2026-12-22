#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 2};
    ακ b[]{2, 3};
    ακ out[5]{};
    τυπ::διαφ_ταξ(a, a + 3, b, b + 2, out);
    τυπ::έξ_κ << (out[1]) << '\n';
}
