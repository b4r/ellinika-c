#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 9};
    ακ b[]{1, 3, 2};
    αυτ result = τυπ::λεξ_τρι(a, a + 3, b, b + 3);
    τυπ::έξ_κ << (result < 0) << '\n';
}
