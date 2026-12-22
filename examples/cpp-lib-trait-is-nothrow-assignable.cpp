#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_ανάθ_αε<ακ&, ακ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_ανάθ_αε<σταθ ακ&, ακ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
