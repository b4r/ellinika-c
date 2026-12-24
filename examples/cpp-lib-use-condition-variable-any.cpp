#include <condition_variable>
#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γεν_μετ_συν changed;
    τυπ::ανδ_αποκ gate;
    τυπ::αποκλ_κλ<τυπ::ανδ_αποκ> guard(gate);
    ακ n = 42;
    changed.wait(guard, [&] { επίστ n != 0; });
    τυπ::έξ_κ << n << '\n';
}
