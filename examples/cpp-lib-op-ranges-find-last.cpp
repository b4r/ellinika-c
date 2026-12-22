#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 1, 3};
    αυτ result = τυπ::πρ_βρ_τελ(a, 1);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
