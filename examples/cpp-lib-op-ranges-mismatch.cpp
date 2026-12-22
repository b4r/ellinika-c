#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 4};
    ακ b[]{1, 2, 5};
    αυτ result = τυπ::πρ_πρ_διαφ(a, b);
    τυπ::έξ_κ << (result.in1 - a) << '\n';
}
