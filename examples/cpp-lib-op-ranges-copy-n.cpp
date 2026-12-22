#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::πρ_αντ_πλ(a, 2, out);
    τυπ::έξ_κ << (out[1]) << '\n';
}
