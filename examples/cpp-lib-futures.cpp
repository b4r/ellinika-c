#include <iostream>
#include <future>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μελ_απ<ακ> result = τυπ::ασύγχ(τυπ::πολ_εκκ::async, [] { επίστ 6 * 7; });
    τυπ::έξ_κ << result.get() << '\n';
}
