#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 4, 3};
    αυτ result = τυπ::τέλ_ταξ(a, a + 4);
    τυπ::έξ_κ << (result - a) << '\n';
}
