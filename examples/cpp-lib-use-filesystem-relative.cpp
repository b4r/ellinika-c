#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ base = τυπ::τρέχ_διαδρ();
    αυτ r = τυπ::σχετ_διαδρ(".", base);
    αυτ p = τυπ::σχετ_αρχδ(".", base);
    τυπ::έξ_κ << (r == "." && p == "." && τυπ::ισοδ_διαδρ(base, ".")) << '\n';
}
