#include <algorithm>
#include <array>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 4> a{3, 2, 1, 2}, b{2, 2, 3, 1};
    αυτ bounds = τυπ::άκρα_εύρ(a.begin(), a.end());
    τυπ::έξ_κ << *bounds.first << ' ' << *bounds.second << ' '
              << τυπ::ίδ_στοιχ(a.begin(), a.end(), b.begin(), b.end()) << '\n';
}
