#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 2, 2, 4};
    αυτ result = τυπ::βρ_διαδ(a, a + 5, 3, 2);
    τυπ::έξ_κ << (result - a) << '\n';
}
