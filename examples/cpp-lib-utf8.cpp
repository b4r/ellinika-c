#include <iostream>
#include <string_view>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ8 text[] = u8"Ω";
    τυπ::όψη_συμβ8 view{text};
    τυπ::έξ_κ << view.size() << '\n';
}
