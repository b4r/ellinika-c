#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_μετ_προσ<σταθ ακ&, διπ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_μετ_προσ<σταθ ακ&, ακ&>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
