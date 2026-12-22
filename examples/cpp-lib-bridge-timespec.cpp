#include <ctime>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_χρ_νανο stamp{};
    αν (τυπ::β_πάρε_χρ(&stamp, TIME_UTC) != TIME_UTC) επίστ 1;
    τυπ::έξ_κ << (stamp.tv_nsec >= 0 && stamp.tv_nsec < 1000000000L) << '\n';
}
