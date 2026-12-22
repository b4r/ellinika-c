#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    αυτ subtract = [](ακ x, ακ y) { επίστ x - y; };
    αυτ result = τυπ::πρ_σύμπ_πρ_θ(a, subtract);
    τυπ::έξ_κ << (result.value.value_or(0)) << '\n';
}
