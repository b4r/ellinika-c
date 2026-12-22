#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::βσ_συμβ<χαρ> text("A\0B", 3);
    τυπ::έξ_κ << text.size() << ' ' << τυπ::γν_χαρ<χαρ>::length(text.c_str()) << '\n';
}
