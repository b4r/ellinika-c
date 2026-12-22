#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::πρ_αντ_εύρ(a, out);
    τυπ::έξ_κ << (out[2]) << '\n';
}
