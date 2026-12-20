#include <algorithm>
#include <iostream>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> v{3, -1, 2, 3};
    αυτ tail = τυπ::βγάλε_αν(v.begin(), v.end(), [](ακ n) {
        επίστ n < 0;
    });
    v.erase(tail, v.end());
    τυπ::σταθ_ταξ(v.begin(), v.end());
    v.erase(τυπ::μον_διαδ(v.begin(), v.end()), v.end());
    για (ακ n : v) τυπ::έξ_κ << n << ' ';
    τυπ::έξ_κ << τυπ::σε_τάξ(v.begin(), v.end()) << '\n';
}
