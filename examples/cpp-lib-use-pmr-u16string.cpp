#include <string>
#include <memory_resource>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_πόρ pool;
    τυπ::πμ_σ_16 word(u"42", &pool);
    τυπ::έξ_κ << word.size() << '\n';
}
