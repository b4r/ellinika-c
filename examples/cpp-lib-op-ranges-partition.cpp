#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    αυτ result = τυπ::πρ_διαχ_εύρ(a, even);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
