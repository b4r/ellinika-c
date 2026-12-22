#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3, 4};
    τυπ::μετ_πίσω(a, a + 3, a + 4);
    τυπ::έξ_κ << (a[2]) << '\n';
}
