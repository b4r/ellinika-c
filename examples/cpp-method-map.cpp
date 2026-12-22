#include <map>
#include <utility>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::χάρτης<ακ, ακ> m, other;
    m.κατ_επι(1, 40);
    m.δοκ_κατ(1, 99);
    m.εισ_ή_αν(1, m.στ_θέσ(1) + 2);
    αυτ node = m.απ_κόμβ(1);
    other.εισ_στ(τυπ::μετακ(node));
    αν (!other.περιλ(1)) επίστ 1;
    τυπ::έξ_κ << other.στ_θέσ(1) << '\n';
}
