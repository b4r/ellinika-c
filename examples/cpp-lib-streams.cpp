#include <iostream>
#include <ostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ value;
    αν (!(τυπ::είσ_κ >> value)) {
        τυπ::σφ_κ << "Invalid input\n";
        επίστ 1;
    }
    τυπ::έξ_κ << 2LL * value << τυπ::τέλ_γρ;
}
