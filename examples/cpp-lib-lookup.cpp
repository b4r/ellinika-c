#include <algorithm>
#include <iostream>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> numbers{1, 2, 4, 4};
    αυτ a = numbers.begin();
    αυτ b = numbers.end();
    αυτ even = [](ακ x) { επίστ x % 2 == 0; };
    αυτ hit = τυπ::βρες_εύρ(a, b, 4);
    αυτ first = τυπ::βρες_αν(a, b, even);
    αν (hit == b || first == b) επίστ 1;
    τυπ::έξ_κ << *hit << ' ' << τυπ::πλήθ_εμφ(a, b, 4) << ' '
              << *first << ' ' << τυπ::μέτρ_αν(a, b, even) << '\n';
}
