#include <array>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σταθ_πίν<ακ, 3> values{10, 20, 30};
    αν (τυπ::κεν_περ(values)) επίστ 1;
    τυπ::τύπ_μεγ_κ last = τυπ::πλήθ_στ(values) - 1;
    σταθ ακ* ptr = τυπ::δείκ_δεδ(values);
    τυπ::έξ_κ << ptr[last] << '\n';
}
