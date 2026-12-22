#include <string_view>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::όψη_συμβ v = "id:42,ok";
    αυτ first = v.πρ_εντ(":,");
    αυτ last = v.τελ_εντ(":,");
    αν (first == τυπ::όψη_συμβ::npos || last <= first) επίστ 1;
    χαρ field[3]{};
    αν (last - first - 1 != 2 || v.αντ_προορ(field, 2, first + 1) != 2) επίστ 1;
    τυπ::έξ_κ << field << '\n';
}
