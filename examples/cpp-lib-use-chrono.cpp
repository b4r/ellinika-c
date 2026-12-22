#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::χιλ_δευτ elapsed{42500};
    αυτ whole = τυπ::μετ_διάρκ<τυπ::δευτ_χρ>(elapsed);
    τυπ::έξ_κ << (whole.count()) << '\n';
}
