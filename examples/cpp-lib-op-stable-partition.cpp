#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 4, 3, 2};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    τυπ::σταθ_διαχ(a, a + 4, even);
    τυπ::έξ_κ << (a[0]) << '\n';
}
