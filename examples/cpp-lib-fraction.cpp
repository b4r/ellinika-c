#include <iostream>
#include <numeric>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a = 18, b = 24;
    ακ divisor = τυπ::μκδ(a, b);
    τυπ::έξ_κ << a / divisor << '/' << b / divisor << ' '
              << τυπ::εκπ(a, b) << '\n';
}
