#include <chrono>
#include <ratio>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Tick = τυπ::χρ_διάρ<ακ, τυπ::στατ_λόγ<1, 4>>;
    Tick elapsed{8};
    τυπ::έξ_κ << τυπ::μετ_διάρκ<τυπ::δευτ_χρ>(elapsed).count() << '\n';
}
