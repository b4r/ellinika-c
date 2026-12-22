#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 1, 2};
    ακ b[]{2, 3};
    ακ out[5]{};
    τυπ::έν_ταξ(a, a + 3, b, b + 2, out);
    τυπ::έξ_κ << (out[3]) << '\n';
}
