#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    ακ out[4]{};
    ακ rest[4]{};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    τυπ::διαχ_αντ(a, a + 4, out, rest, even);
    τυπ::έξ_κ << (out[1] + rest[1]) << '\n';
}
