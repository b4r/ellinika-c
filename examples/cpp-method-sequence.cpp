#include <deque>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::ουρ_2<ακ> q{2};
    q.πρόσθ_αρχ(7);
    q.αφ_πρ();
    q.κατασκ_αρχ(40);
    q.εισ_στ(q.αρχ_δοχ() + 1, 8);
    q.διαγρ_στ(q.αρχ_δοχ() + 1);
    τυπ::έξ_κ << q.πρώτ_στ() + q.τελ_στ() << '\n';
}
