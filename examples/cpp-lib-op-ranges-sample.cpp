#include <algorithm>
#include <random>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    ακ out[4]{};
    τυπ::γεν_μερ engine{42};
    αυτ result = τυπ::πρ_τυχ_δείγ(a, out, 2, engine);
    τυπ::έξ_κ << (result - out) << '\n';
}
