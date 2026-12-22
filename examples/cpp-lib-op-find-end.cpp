#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 1, 2, 3};
    ακ b[]{1, 2};
    αυτ result = τυπ::τελ_υπακ(a, a + 5, b, b + 2);
    τυπ::έξ_κ << (result - a) << '\n';
}
