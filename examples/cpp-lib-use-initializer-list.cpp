#include <initializer_list>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::λίστ_αρχ<ακ> values{10, 30, 2};
    ακ sum = 0;
    για (ακ x : values) sum += x;
    τυπ::έξ_κ << (sum) << '\n';
}
