#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> sorted{1, 4, 4, 8};
    αυτ a = sorted.begin();
    αυτ b = sorted.end();
    αυτ low = τυπ::κάτω_όρ(a, b, 4);
    αυτ high = τυπ::άνω_όρ(a, b, 4);
    τυπ::έξ_κ << τυπ::δυαδ_εύρ(a, b, 4) << ' '
              << τυπ::απόστ_επ(low, high) << '\n';
}
