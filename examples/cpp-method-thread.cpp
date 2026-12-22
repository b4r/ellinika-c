#include <thread>
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ m;
    τυπ::μετ_συνθ cv;
    ακ value = 0;
    τυπ::νήμα worker([&] {
        τυπ::φρ_κλ<τυπ::αμ_αποκ> held(m);
        value = 42;
        cv.ειδ_ένα();
    });
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(m);
    cv.αναμ_σήμ(guard, [&] { επίστ value != 0; });
    αν (guard.κατ_κλδ()) guard.ξεκλ_αντ();
    cv.ειδ_όλα();
    αν (worker.επιδ_αναμ()) worker.περ_νήμ();
    τυπ::έξ_κ << value << '\n';
}
