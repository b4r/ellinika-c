#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_πρκ_ττ<ακ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_πρκ_ττ<ακ&>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
