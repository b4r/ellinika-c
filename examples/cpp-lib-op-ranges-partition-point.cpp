#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{2, 4, 1, 3};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    αυτ result = τυπ::πρ_σημ_διαχ(a, even);
    τυπ::έξ_κ << (result - a) << '\n';
}
