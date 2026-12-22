#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ n = 0;
    { τυπ::νήμ_αυτ worker([&]{ n = 42; }); }
    τυπ::έξ_κ << (n) << '\n';
}
