#include <atomic>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::β_ατ_σημ flag{};
    λογικ before = flag.ελ_θέσ_σημ();
    λογικ during = flag.δες_σημ() && flag.δες_σημ();
    flag.καθ_δοχ();
    τυπ::έξ_κ << before << ' ' << during << ' ' << flag.δες_σημ() << '\n';
}
