#include <unordered_map>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::χάρτ_κατ<ακ, ακ> m{{1, 42}};
    m.ανακ_κάδ(8);
    αν (m.πλ_κάδ() < 8 || m.συντ_πλ() <= 0) επίστ 1;
    τυπ::έξ_κ << m.στ_θέσ(1) << '\n';
}
