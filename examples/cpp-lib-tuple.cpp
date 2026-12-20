#include <iostream>
#include <tuple>
#include <utility>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::πλειάδα<ακ, ακ> point = τυπ::φτ_πλδ(4, 7);
    ακ x, y;
    τυπ::σύνδ_αν(x, y) = point;
    τυπ::αντάλ(x, y);
    τυπ::έξ_κ << τυπ::στ_πλδ<0>(point) << ' '
              << x << ' ' << y << '\n';
}
