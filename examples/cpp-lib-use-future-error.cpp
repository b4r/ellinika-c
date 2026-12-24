#include <future>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::υπόσχ<ακ> source;
    αυτ first = source.get_future();
    δοκ {
        (κενό)source.get_future();
    } πιάσε (σταθ τυπ::εξ_μελ& e) {
        αυτ ec = e.code();
        λογικ known = ec.category() == τυπ::κατ_σφ_μελ();
        τυπ::έξ_κ << (known && ec == τυπ::σφ_μελ::future_already_retrieved) << '\n';
    }
}
