#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 3> values{};
    αυτ a = values.begin();
    αυτ b = values.end();
    τυπ::γέμ_διαδ(a, b, 3);
    τυπ::έξ_κ << *τυπ::ελάχ_στ(a, b) << ' '
              << *τυπ::μέγ_στ(a, b) << ' '
              << τυπ::συσσ(a, b, 0) << '\n';
}
