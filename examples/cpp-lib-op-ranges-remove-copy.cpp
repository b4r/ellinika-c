#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::πρ_αντ_χωρ(a, out, 2);
    τυπ::έξ_κ << (out[1]) << '\n';
}
