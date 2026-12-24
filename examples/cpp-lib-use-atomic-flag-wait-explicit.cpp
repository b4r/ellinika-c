#include <atomic>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_σημ state{};
    τυπ::νήμα worker([&] {
        state.test_and_set();
        τυπ::ειδ_ολ_ατμσ(&state);
    });
    τυπ::αναμ_ατμσ_ρ(&state, ψευδές, τυπ::αποκτ_μν);
    worker.join();
    τυπ::έξ_κ << τυπ::αν_ατμσ_ρ(&state, τυπ::αποκτ_μν) << '\n';
}
