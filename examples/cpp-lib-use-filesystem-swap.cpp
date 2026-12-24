#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ a("old"), b("new");
    αυτ before = τυπ::κατκ_διαδρ(a);
    τυπ::αντ_διαδρ(a, b);
    τυπ::έξ_κ << (b == "old" && τυπ::κατκ_διαδρ(b) == before) << '\n';
}
