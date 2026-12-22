#include <numeric>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    αυτ plusValues = [](ακ x, ακ y) { επίστ x + y; };
    αυτ square = [](ακ x) { επίστ x * x; };
    τυπ::μετ_συμπ_σάρ(a, a + 3, out, plusValues, square);
    τυπ::έξ_κ << (out[2]) << '\n';
}
