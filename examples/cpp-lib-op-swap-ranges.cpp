#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ b[]{4, 5, 6};
    τυπ::αντλ_εύρ(a, a + 3, b);
    τυπ::έξ_κ << (a[1]) << '\n';
}
