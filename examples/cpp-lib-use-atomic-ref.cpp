#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    στοίχ_ως(τυπ::ατομ_αν<ακ>::required_alignment) ακ n = 40;
    {
        τυπ::ατομ_αν<ακ> value(n);
        value.fetch_add(2);
    }
    τυπ::έξ_κ << n << '\n';
}
