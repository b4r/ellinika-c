#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 1, 2, 1};
    ακ out[4]{};
    τυπ::πρ_αντ_μον(a, out);
    τυπ::έξ_κ << (out[2]) << '\n';
}
