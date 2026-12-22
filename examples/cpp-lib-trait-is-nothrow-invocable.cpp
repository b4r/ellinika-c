#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κλ_αε<ακ (*)() χωρ_εξ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κλ_αε<ακ (*)()>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
