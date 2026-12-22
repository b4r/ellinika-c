#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{3, 2, 1, 4};
    αυτ byParity = [](ακ x, ακ y) { επίστ x % 2 < y % 2; };
    τυπ::πρ_σταθ_ταξ(a, byParity);
    τυπ::έξ_κ << (a[0]) << '\n';
}
