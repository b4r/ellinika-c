#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_χαρ16 item1{40};
    item1.store(42);
    τυπ::έξ_κ << (item1.load() == 42) << '\n';
}
