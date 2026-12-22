#include <string>
#include <memory_resource>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_πόρ pool;
    τυπ::πμ_συμβ values{&pool};
    values = "42";
    τυπ::έξ_κ << values << '\n';
}
