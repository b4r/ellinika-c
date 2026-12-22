#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{4, 2, 1, 3};
    τυπ::πρ_κατά_βαθ(a, a + 2);
    τυπ::έξ_κ << (a[2]) << '\n';
}
