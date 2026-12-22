#include <shared_mutex>
#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κοιν_κλ m;
    ακ value = 0;
    { std::unique_lock write_lock(m); value = 42; }
    τυπ::κοιν_προσβ read_lock(m);
    τυπ::έξ_κ << (value) << '\n';
}
