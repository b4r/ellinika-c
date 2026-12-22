#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_σύνθ<ακ&>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_σύνθ<διπ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
