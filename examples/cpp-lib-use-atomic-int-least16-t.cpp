#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_τακ16 item1{40};
    item1.store(42);
    τυπ::β_ατ_ταακ16 item2{40};
    item2.store(42);
    τυπ::έξ_κ << (item1.load() == 42) << ' ' << (item2.load() == 42) << '\n';
}
