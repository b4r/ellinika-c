#include <atomic>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{0};
    n.γρ_ατ(10);
    ακ first = n.αντ_ατ(40);
    ακ second = n.παρ_πρ(5);
    ακ third = n.παρ_αφ(3);
    τυπ::έξ_κ << first << ' ' << second << ' ' << third << ' ' << n.αν_ατ() << '\n';
}
