#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    τυπ::αντ_ανστ(a, a + 3, out);
    τυπ::έξ_κ << (out[0]) << '\n';
}
