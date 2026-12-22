#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ check[3]{};
    τυπ::μετακ(a, a + 3, check);
    ακ out[3]{};
    τυπ::πρ_μετακ(a, out);
    αν (check[2] != out[2]) επίστ 1;
    τυπ::έξ_κ << (out[2]) << '\n';
}
