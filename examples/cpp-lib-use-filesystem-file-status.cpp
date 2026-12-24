#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κατ_στ_αρ unknown{};
    τυπ::κατ_στ_αρ missing{τυπ::είδ_αρ::not_found};
    τυπ::έξ_κ << τυπ::γνωστ_καταρ(unknown) << ' ' << τυπ::γνωστ_καταρ(missing) << ' ' << τυπ::υπ_διαδρ(missing) << '\n';
}
