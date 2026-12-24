#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κατ_στ_αρ sample{τυπ::είδ_αρ::fifo};
    τυπ::κατ_στ_αρ folder{τυπ::είδ_αρ::directory};
    τυπ::έξ_κ << τυπ::είν_άλλαρ(sample) << ' ' << τυπ::είν_άλλαρ(folder) << '\n';
}
