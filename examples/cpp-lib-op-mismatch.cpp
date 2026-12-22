#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 4};
    ακ b[]{1, 2, 5};
    αυτ result = τυπ::πρ_διαφ(a, a + 3, b, b + 3);
    τυπ::έξ_κ << (result.first - a) << '\n';
}
