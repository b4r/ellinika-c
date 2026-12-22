#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κατ_αν_αε<ακ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κατ_αν_αε<ακ[2]>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
