#include <variant>
#include <any>
#include <typeinfo>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::εναλλ<διπ, ακ> item = 42;
    αν (item.άτιμ_εξ() || item.θ_εναλ() != 1) επίστ 1;
    τυπ::οποιαδ box = τυπ::στ_πλδ<ακ>(item);
    αν (box.τύπ_περ() != ταυτ_τύπ(ακ)) επίστ 1;
    τυπ::έξ_κ << τυπ::ανάκ_γεν<ακ>(box) << '\n';
}
