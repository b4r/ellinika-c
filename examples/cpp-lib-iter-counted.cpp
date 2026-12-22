#include <iterator>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{40, 2, 8};
    τυπ::επ_πλ<ακ*> p(a, 2);
    τυπ::τ_πρ_ορ last = τυπ::πρ_τέλ;
    ακ sum = 0;
    όσο (p != last) sum += *p++;
    τυπ::έξ_κ << sum << '\n';
}
