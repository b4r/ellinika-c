#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κατ_ττ<ακ, διπ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κατ_ττ<ακ, ακ*>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
