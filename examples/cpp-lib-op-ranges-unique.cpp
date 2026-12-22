#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 1, 2, 1};
    αυτ result = τυπ::πρ_μον_διαδ(a);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
