#include <iostream>
#include <typeinfo>
#include <ellinika-c/ελληνικά.hpp>

δομή Base {
προστ:
    ακ n = 21;
δημ:
    εικ ακ read() σταθ { επίστ n; }
    εικ ~Base() = προεπ;
};
δομή Derived τελ : Base {
    ακ read() σταθ επαν { επίστ n * 2; }
};

ακ κύρια() {
    Derived object;
    Base& base = object;
    σταθ τυπ::πληρ_τύπ& kind = ταυτ_τύπ(base);
    αν (kind == ταυτ_τύπ(Derived) && δυν_μετ<Derived*>(&base) != κεν_δ)
        τυπ::έξ_κ << base.read() << '\n';
}
