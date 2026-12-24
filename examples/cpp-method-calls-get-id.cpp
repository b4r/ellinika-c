#include <thread>
#include <stop_token>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::νήμ_αυτ worker([] {});
    αυτ id = worker.κωδ_νημ();
    αυτ source = worker.πάρε_πδ();
    αυτ token = worker.πάρε_δν();
    source.ζήτ_δκ();
    worker.περ_νήμ();
    τυπ::έξ_κ << (id != worker.κωδ_νημ() && token.αίτ_δκ()) << '\n';
}
