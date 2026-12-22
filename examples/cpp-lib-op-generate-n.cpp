#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ n = 3;
    αυτ nextValue = [&]() { επίστ ++n; };
    τυπ::παρ_πλ(a, 2, nextValue);
    τυπ::έξ_κ << (a[1]) << '\n';
}
