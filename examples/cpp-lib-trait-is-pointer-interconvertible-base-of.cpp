#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Base { ακ item; };
δομή Child : Base {};

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_βάσ_δκ<Base, Child>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_βάσ_δκ<Child, Base>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
