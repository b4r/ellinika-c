#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{4, 2, 1, 3};
    αυτ result = τυπ::τέλ_σωρ(a, a + 4);
    τυπ::έξ_κ << (result - a) << '\n';
}
