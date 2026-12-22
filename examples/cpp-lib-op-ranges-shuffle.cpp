#include <algorithm>
#include <random>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    τυπ::γεν_μερ engine{42};
    τυπ::πρ_τυχ_ανάμ(a, engine);
    τυπ::έξ_κ << (a[0] + a[1] + a[2] + a[3]) << '\n';
}
