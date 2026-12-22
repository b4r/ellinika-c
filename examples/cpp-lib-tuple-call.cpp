#include <iostream>
#include <tuple>
#include <utility>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ values = τυπ::ζεύγ<ακ, ακ>{6, 7};
    αυτ multiply = [](ακ x, ακ y) { επίστ x * y; };
    τυπ::έξ_κ << τυπ::εφ_πλ(multiply, values) << '\n';
}
