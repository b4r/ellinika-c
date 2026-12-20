#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> scores{12, 7, 18};
    τυπ::ταξ_εύρ(τυπ::αρχ_εύρ(scores), τυπ::τέλ_εύρ(scores));
    τυπ::έξ_κ << τυπ::πλήθ_στ(scores) << ' ' << scores[0] << '\n';
}
