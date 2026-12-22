#include <barrier>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ count = 0;
    τυπ::φραγ_συγχ gate(1, [&]() noexcept { ++count; });
    gate.arrive_and_wait();
    gate.arrive_and_wait();
    τυπ::έξ_κ << (count) << '\n';
}
