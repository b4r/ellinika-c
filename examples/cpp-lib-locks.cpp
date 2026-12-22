#include <iostream>
#include <mutex>
#include <thread>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ guard;
    ακ total = 0, calls = 0;
    αυτ record = [&] {
        τυπ::φρ_κλ<τυπ::αμ_αποκ> hold(guard);
        total += 21;
        ++calls;
    };
    τυπ::νήμα worker(record);
    record();
    worker.join();
    τυπ::έξ_κ << total << ' ' << calls << '\n';
}
