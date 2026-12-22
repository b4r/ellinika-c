#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_μηδ_δεικ<τύπ_εκφ(κεν_δ)>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_μηδ_δεικ<ακ*>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
