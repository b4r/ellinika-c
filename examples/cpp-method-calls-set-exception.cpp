#include <future>
#include <exception>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::υπόσχ<ακ> p;
    αυτ f = p.πάρε_μελ();
    p.όρ_εξ_υπ(τυπ::δημ_δκ_εξ(42));
    δοκ { f.πάρε_περ(); }
    πιάσε (ακ code) { τυπ::έξ_κ << code << '\n'; }
}
