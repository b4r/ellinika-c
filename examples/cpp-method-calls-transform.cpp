#include <optional>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    για (τυπ::προαιρ<ακ> n : {τυπ::προαιρ<ακ>{21}, τυπ::προαιρ<ακ>{}}) {
        αυτ doubled = n.μετασ_τιμ([](ακ x) { επίστ x * 2; });
        αυτ valid = doubled.συν_τιμ([](ακ x) -> τυπ::προαιρ<ακ> {
            αν (x > 0) επίστ x;
            επίστ τυπ::απ_τιμ;
        });
        αυτ result = valid.αλλ_δοκ([] { επίστ τυπ::προαιρ<ακ>{0}; });
        τυπ::έξ_κ << *result << '\n';
    }
}
