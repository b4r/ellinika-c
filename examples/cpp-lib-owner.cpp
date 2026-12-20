#include <iostream>
#include <memory>
#include <utility>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μον_δείκ<ακ> first = τυπ::φτ_μον<ακ>(42);
    αυτ second = τυπ::μετακ(first);
    αν (first || !second) επίστ 1;
    τυπ::έξ_κ << *second << '\n';
}
