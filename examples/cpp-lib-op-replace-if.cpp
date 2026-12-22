#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    τυπ::αντικ_αν(a, a + 3, even, 9);
    τυπ::έξ_κ << (a[1]) << '\n';
}
