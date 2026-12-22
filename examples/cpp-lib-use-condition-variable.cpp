#include <condition_variable>
#include <mutex>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ lock;
    τυπ::μετ_συνθ changed;
    ακ value = 0;
    τυπ::νήμα writer([&] {
        { τυπ::φρ_κλ guard(lock); value = 42; }
        changed.notify_one();
    });
    {
        std::unique_lock guard(lock);
        changed.wait(guard, [&]{ επίστ value != 0; });
    }
    writer.join();
    τυπ::έξ_κ << (value) << '\n';
}
