#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    αυτ subtract = [](ακ x, ακ y) { επίστ x - y; };
    αυτ result = τυπ::πρ_σύμπ_δε(a, 10, subtract);
    τυπ::έξ_κ << (result) << '\n';
}
