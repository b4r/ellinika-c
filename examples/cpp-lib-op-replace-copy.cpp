#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::αντ_αντικ(a, a + 3, out, 2, 9);
    τυπ::έξ_κ << (out[1]) << '\n';
}
