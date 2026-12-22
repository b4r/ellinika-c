#include <memory>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    αυτ p = τυπ::φτ_κοιν<ακ>(42);
    τυπ::ασθ_δείκ<ακ> w = p;
    αυτ q = w.κλείδ_αντ();
    p.επαν_αντ();
    αν (w.έληξ() || q.πλ_κατ() != 1) επίστ 1;
    τυπ::έξ_κ << *q << '\n';
}
