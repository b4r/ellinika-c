#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 1, 2, 1};
    ακ out[4]{};
    τυπ::αντ_μον(a, a + 4, out);
    τυπ::έξ_κ << (out[2]) << '\n';
}
