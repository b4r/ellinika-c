#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 3, 4, 5};
    ακ b[]{4, 3};
    αυτ result = τυπ::πρ_πρ_από(a, b);
    τυπ::έξ_κ << (result - a) << '\n';
}
