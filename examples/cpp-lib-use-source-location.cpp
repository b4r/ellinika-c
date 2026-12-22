#include <source_location>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

αυτ line(τυπ::θέσ_πηγ p = τυπ::θέσ_πηγ::current()) {
    επίστ p.line();
}

ακ κύρια() {
    τυπ::έξ_κ << (line() > 0) << '\n';
}
