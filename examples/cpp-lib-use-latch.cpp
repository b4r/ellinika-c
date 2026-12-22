#include <latch>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::πύλ_μετρ done(2);
    done.count_down();
    done.count_down();
    done.wait();
    τυπ::έξ_κ << (42) << '\n';
}
