#include <typeindex>
#include <typeinfo>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::δείκ_ταυτ a(typeid(42)), b(typeid(ακ));
    τυπ::έξ_κ << (a == b) << '\n';
}
