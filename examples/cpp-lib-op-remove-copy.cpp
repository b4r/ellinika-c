#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::αντ_χωρ(a, a + 3, out, 2);
    τυπ::έξ_κ << (out[1]) << '\n';
}
