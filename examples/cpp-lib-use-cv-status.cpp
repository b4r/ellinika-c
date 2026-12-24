#include <condition_variable>
#include <mutex>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μετ_συνθ cv;
    τυπ::αμ_αποκ gate;
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(gate);
    τυπ::κατ_αναμ_σ status = cv.wait_for(guard, τυπ::χιλ_δευτ{1});
    λογικ known = status == τυπ::κατ_αναμ_σ::timeout || status == τυπ::κατ_αναμ_σ::no_timeout;
    τυπ::έξ_κ << (known && guard.owns_lock()) << '\n';
}
