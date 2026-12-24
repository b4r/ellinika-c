#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ absolute = τυπ::απλ_διαδρ(".");
    αυτ resolved = τυπ::καν_υπδ(".");
    αυτ normalized = τυπ::καν_προθ(".");
    τυπ::έξ_κ << (absolute.is_absolute() && resolved == normalized) << '\n';
}
