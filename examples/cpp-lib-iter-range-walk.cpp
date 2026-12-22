#include <iterator>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{2, 0, 40};
    ακ* p = a;
    τυπ::προ_περ(p, 1);
    αυτ left = τυπ::πρ_θ_περ(p);
    αυτ right = τυπ::επ_θ_περ(p);
    τυπ::αντλ_περ(left, right);
    τυπ::έξ_κ << *left + *right << '\n';
}
