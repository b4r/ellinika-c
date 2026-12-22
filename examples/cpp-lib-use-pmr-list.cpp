#include <list>
#include <memory_resource>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_πόρ pool;
    τυπ::πμ_διπ_λίστ<ακ> values{&pool};
    values.push_back(42);
    τυπ::έξ_κ << values.front() << '\n';
}
