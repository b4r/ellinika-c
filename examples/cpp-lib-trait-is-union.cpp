#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ένωση Choice { ακ i; διπ x; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_ένωσ<Choice>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_ένωσ<ακ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
