#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 1, 2, 3};
    ακ b[]{1, 2};
    αυτ result = τυπ::πρ_τελ_υπακ(a, b);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
