#include <semaphore>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μετρ_σημ<2> slots(2);
    τυπ::δυαδ_σημ ready(0);
    slots.acquire();
    ready.release();
    ready.acquire();
    slots.release();
    τυπ::έξ_κ << (42) << '\n';
}
