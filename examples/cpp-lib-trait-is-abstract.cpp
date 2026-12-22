#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Abstract { εικ ακ read() = 0; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_αφηρ<Abstract>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_αφηρ<Box>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
