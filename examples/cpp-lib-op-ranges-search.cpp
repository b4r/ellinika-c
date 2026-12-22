#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 2, 3};
    ακ b[]{2, 3};
    αυτ result = τυπ::πρ_βρες_υπακ(a, b);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
