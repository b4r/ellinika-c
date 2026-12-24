#include <filesystem>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ p("src/tmp/../lib/a.cpp");
    αυτ clean = p.καν_λεκ();
    αυτ rel = clean.σχετ_λεκ("src");
    αυτ near = clean.πλησ_λεκ("src");
    αν (rel == near) τυπ::έξ_κ << rel.διαδ_καθ() << '\n';
}
