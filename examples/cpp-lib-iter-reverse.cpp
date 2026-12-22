#include <iterator>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{4, 2};
    τυπ::αντ_επ<σταθ ακ*> p = τυπ::στ_αν_αρ(a);
    ακ sum = 0;
    όσο (p != τυπ::στ_αν_τε(a)) sum = sum * 10 + *p++;
    τυπ::έξ_κ << sum << '\n';
}
