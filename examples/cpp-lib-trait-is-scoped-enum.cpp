#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

απαριθ κλ Color : ακ { red, blue };
απαριθ Plain { green };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_απαρ_εμβ<Color>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_απαρ_εμβ<Plain>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
