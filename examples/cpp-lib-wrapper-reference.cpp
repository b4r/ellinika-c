#include <functional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ n = 40;
    τυπ::περ_αναφ<ακ> ref(n);
    αυτ second = ref;
    second.get() += 2;
    τυπ::έξ_κ << n << '\n';
}
