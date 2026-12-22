#include <memory>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    αυτ p = τυπ::φτ_μον<ακ>(42);
    αυτ borrowed = p.πάρε_περ();
    τυπ::μον_δείκ<ακ> q(p.παρ_ιδ());
    αν (p || borrowed != q.πάρε_περ()) επίστ 1;
    τυπ::έξ_κ << *q << '\n';
}
