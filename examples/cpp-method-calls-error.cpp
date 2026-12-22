#include <expected>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::αποτ_σφ<ακ, ακ> result(τυπ::ετ_απ, 42);
    αν (result.έχ_τιμ()) επίστ 1;
    τυπ::έξ_κ << result.τιμ_σφαλ() << '\n';
}
