#include <atomic>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_σημ state{};
    τυπ::νήμα worker([&] {
        state.test_and_set();
        τυπ::ειδ_1_ατμσ(&state);
    });
    τυπ::αναμ_ατμσ(&state, ψευδές);
    worker.join();
    τυπ::έξ_κ << τυπ::αν_ατμσ(&state) << '\n';
}
