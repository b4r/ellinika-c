#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 2};
    ακ b[]{2, 3};
    ακ out[5]{};
    τυπ::πρ_τομ_ταξ(a, b, out);
    τυπ::έξ_κ << (out[0]) << '\n';
}
