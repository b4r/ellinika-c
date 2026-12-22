#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Empty {};

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κεν_κλ<Empty>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κεν_κλ<Box>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
