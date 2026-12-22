#include <unordered_set>
#include <memory_resource>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_πόρ pool;
    τυπ::πμ_αδ_πολσ<ακ> values{&pool};
    values.insert(42);
    τυπ::έξ_κ << *values.find(42) << '\n';
}
