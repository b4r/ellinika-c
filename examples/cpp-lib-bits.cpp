#include <bitset>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σύν_μπιτ<8> bits(β2(101010));
    τυπ::έξ_κ << bits << ' ';
    bits.set(0);
    τυπ::έξ_κ << bits << ' ' << bits.to_ulong() << '\n';
}
