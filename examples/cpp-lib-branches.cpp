#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

απαριθ κλ Action { skip, add, stop };
ακ κύρια() {
    ακ total = 0;
    για (ακ n = 0; n < 6; ++n) {
        Action action;
        αν (n == 4) action = Action::stop;
        αλλ action = n % 2 == 0 ? Action::skip : Action::add;
        επίλ (action) {
            περ Action::skip: συνέχ;
            περ Action::add: total += n; σπάσε;
            προεπ: σπάσε;
        }
        αν (action == Action::stop) σπάσε;
    }
    τυπ::έξ_κ << total << '\n';
}
