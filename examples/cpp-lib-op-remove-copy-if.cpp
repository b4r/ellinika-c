#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    ακ out[4]{};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    τυπ::αντ_εκτ(a, a + 4, out, even);
    τυπ::έξ_κ << (out[1]) << '\n';
}
