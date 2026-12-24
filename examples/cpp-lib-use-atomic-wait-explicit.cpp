#include <atomic>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> state{0};
    τυπ::νήμα worker([&] {
        state.store(42);
        τυπ::ειδ_ολ_ατμ(&state);
    });
    τυπ::αναμ_ατμ_ρ(&state, 0, τυπ::αποκτ_μν);
    worker.join();
    τυπ::έξ_κ << state.load() << '\n';
}
