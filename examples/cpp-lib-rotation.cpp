#include <algorithm>
#include <array>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 4> a{};
    τυπ::σταθ_πίν<ακ, 4> expected{9, 1, 1, 9};
    τυπ::γέμ_εύρ(a.begin(), a.end(), 1);
    τυπ::αντικ_τιμ(a.begin(), a.begin() + 2, 1, 9);
    τυπ::κυκ_μετ(a.begin(), a.begin() + 1, a.end());
    τυπ::έξ_κ << τυπ::ίσα_εύρ(a.begin(), a.end(),
                              expected.begin(), expected.end()) << '\n';
}
