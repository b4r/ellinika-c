#include <future>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::συσκ_εργ<ακ(ακ)> task([](ακ x) { επίστ x * 2; });
    αυτ value = task.get_future();
    task(21);
    αν (value.wait_for(τυπ::δευτ_χρ{0}) != τυπ::κατ_μελ::ready) επίστ 1;
    τυπ::έξ_κ << value.get() << '\n';
}
