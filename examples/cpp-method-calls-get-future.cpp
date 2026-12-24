#include <future>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::υπόσχ<ακ> p;
    αυτ f = p.πάρε_μελ();
    αυτ s = f.μοίρ_απ();
    p.όρ_υπ(21);
    τυπ::έξ_κ << f.έχει_κκ() << ' ' << s.πάρε_περ() + s.πάρε_περ() << '\n';
}
