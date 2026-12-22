#include <algorithm>
#include <random>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    ακ out[4]{};
    τυπ::γεν_μερ engine{42};
    αυτ result = τυπ::τυχ_δείγ(a, a + 4, out, 2, engine);
    τυπ::έξ_κ << (result - out) << '\n';
}
