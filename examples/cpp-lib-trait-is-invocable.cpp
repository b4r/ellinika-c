#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κλήσ<ακ (*)(ακ), ακ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κλήσ<ακ (*)(ακ), ακ*>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
