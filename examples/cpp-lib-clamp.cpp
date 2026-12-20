#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a = 100, b = 10;
    ακ lower = τυπ::ελάχ_δύο(a, b);
    ακ upper = τυπ::μέγ_δύο(a, b);
    αυτ bounds = τυπ::άκρα_δύο(a, b);
    τυπ::έξ_κ << bounds.first << ' ' << bounds.second << ' '
              << τυπ::εντ_ορ(120, lower, upper) << '\n';
}
