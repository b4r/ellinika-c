#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Cleanup = τυπ::προεπ_διαγ<ακ>;
    τυπ::κοιν_δείκ<ακ> p(νέο ακ(42), Cleanup{});
    αυτ cleanup = τυπ::βρ_διαγ<Cleanup>(p);
    τυπ::έξ_κ << (cleanup ? *p : 0) << '\n';
}
