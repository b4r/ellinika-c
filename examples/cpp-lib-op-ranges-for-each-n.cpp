#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ sum = 0;
    αυτ add = [&](ακ x) { sum += x; };
    τυπ::πρ_για_πλ(a, 2, add);
    τυπ::έξ_κ << (sum) << '\n';
}
