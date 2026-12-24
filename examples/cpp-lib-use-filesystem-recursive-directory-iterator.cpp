#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αναδ_επκατ empty;
    ακ count = 0;
    για (αυτ it = τυπ::αρχ_διασκ(empty); it != τυπ::τέλ_διασκ(empty); ++it) {
        ++count;
    }
    τυπ::έξ_κ << count << '\n';
}
