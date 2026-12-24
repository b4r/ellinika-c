#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ημ_εβδ day{τυπ::ημ_συσ{}};
    τυπ::έξ_κ << day.iso_encoding() << '\n';
}
