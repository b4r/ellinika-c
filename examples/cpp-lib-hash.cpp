#include <initializer_list>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::σύν_κατ<ακ> ids;
    τυπ::χάρτ_κατ<ακ, ακ> visits;
    για (ακ id : {5, 6, 5}) {
        ids.insert(id);
        ++visits[id];
    }
    τυπ::έξ_κ << ids.size() << ' ' << visits.at(5) << '\n';
}
