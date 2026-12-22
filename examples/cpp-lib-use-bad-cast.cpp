#include <typeinfo>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        δομή Base { εικ ~Base() = προεπ; };
        δομή Child : Base {};
        Base item;
        (κενό)δυν_μετ<Child&>(item);
    } πιάσε (σταθ τυπ::απ_δυνμ&) {
        τυπ::έξ_κ << "caught" << '\n';
    }
}
