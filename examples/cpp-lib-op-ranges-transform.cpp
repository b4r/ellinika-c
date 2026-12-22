#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ out[3]{};
    αυτ square = [](ακ x) { επίστ x * x; };
    τυπ::πρ_μετασχ_εύρ(a, out, square);
    τυπ::έξ_κ << (out[2]) << '\n';
}
