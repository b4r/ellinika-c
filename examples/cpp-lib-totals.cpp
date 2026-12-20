#include <array>
#include <iostream>
#include <numeric>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 3> a{2, 3, 4}, totals{}, restored{};
    τυπ::μερ_άθρ(a.begin(), a.end(), totals.begin());
    τυπ::διαδ_διαφ(totals.begin(), totals.end(), restored.begin());
    για (ακ n : restored) τυπ::έξ_κ << n << ' ';
    τυπ::έξ_κ << τυπ::εσ_γιν(a.begin(), a.end(), a.begin(), 0) << '\n';
}
