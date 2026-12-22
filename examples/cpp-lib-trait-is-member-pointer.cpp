#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_δκ_μέλ<ακ Box::*>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_δκ_μέλ<ακ*>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
