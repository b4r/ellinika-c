#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ n = 3;
    αυτ nextValue = [&]() { επίστ ++n; };
    τυπ::πρ_γέμ_γεν(a, nextValue);
    τυπ::έξ_κ << (a[2]) << '\n';
}
