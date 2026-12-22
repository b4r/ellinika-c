#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ημ_πλήρ date{τυπ::ημ_έτος{2024}, τυπ::ημ_μήν{2}, τυπ::ημ_μήν_αρ{29}};
    τυπ::έξ_κ << (date.ok()) << '\n';
}
