#include <optional>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::προαιρ<ακ> x = 40;
    αν (!x.έχ_τιμ()) επίστ 1;
    ακ n = x.ανάκ_τιμ();
    x.επαν_αντ();
    τυπ::έξ_κ << n + x.τιμ_ή(2) << '\n';
}
