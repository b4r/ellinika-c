#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    τυπ::αντ_αντικ_αν(a, a + 3, out, even, 9);
    τυπ::έξ_κ << (out[1]) << '\n';
}
