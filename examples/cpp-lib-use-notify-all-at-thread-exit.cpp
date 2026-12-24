#include <condition_variable>
#include <mutex>
#include <thread>
#include <utility>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μετ_συνθ cv;
    τυπ::αμ_αποκ gate;
    ακ result = 0;
    τυπ::νήμα worker([&] {
        τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(gate);
        result = 42;
        τυπ::ειδ_τέλ_νημ(cv, τυπ::μετακ(guard));
    });
    {
        τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(gate);
        cv.wait(guard, [&] { επίστ result != 0; });
    }
    worker.join();
    τυπ::έξ_κ << result << '\n';
}
