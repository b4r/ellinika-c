#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{2, 4, 6, 7};
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    αυτ result = τυπ::πρ_βρες_όχι(a, even);
    τυπ::έξ_κ << (result - a) << '\n';
}
