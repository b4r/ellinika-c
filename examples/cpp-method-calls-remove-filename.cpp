#include <filesystem>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ p("out/main.cpp");
    p.αφ_ον_αρ();
    p.άλλαξ_ον("demo.cpp");
    p.άλλαξ_επ(".o");
    p.διαχ_συσ();
    τυπ::έξ_κ << p.διαδ_καθ() << '\n';
}
