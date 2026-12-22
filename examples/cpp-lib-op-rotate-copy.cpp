#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    ακ out[4]{};
    τυπ::αντ_κυκ(a, a + 1, a + 4, out);
    τυπ::έξ_κ << (out[3]) << '\n';
}
