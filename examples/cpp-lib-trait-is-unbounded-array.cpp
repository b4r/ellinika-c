#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_πίν_άγν<ακ[]>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_πίν_άγν<ακ[3]>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
