#include <algorithm>
#include <array>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 3> data{-2, 0, 3};
    αυτ positive = [](ακ x) { επίστ x > 0; };
    αυτ a = data.begin();
    αυτ b = data.end();
    τυπ::έξ_κ << τυπ::όλα_αν(a, b, positive) << ' '
              << τυπ::κάποιο_αν(a, b, positive) << ' '
              << τυπ::κανένα_αν(a, b, positive) << '\n';
}
