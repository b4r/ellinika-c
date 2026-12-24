#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::χρ_συσ<τυπ::δευτ_χρ> epoch{};
    τυπ::ημ_συσ day{τυπ::ημ_χρ{1}};
    τυπ::δευτ_συσ later = day;
    τυπ::έξ_κ << (later - epoch).count() << '\n';
}
