#include <unordered_map>
#include <memory_resource>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_πόρ pool;
    τυπ::πμ_χάρτ_κατ<ακ, ακ> values{&pool};
    values.emplace(7, 42);
    τυπ::έξ_κ << values.find(7)->second << '\n';
}
