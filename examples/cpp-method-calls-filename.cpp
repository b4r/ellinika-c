#include <filesystem>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ p("src/demo.tar.gz");
    αν (!p.έχει_ον() || !p.έχει_επ()) επίστ 1;
    αυτ name = p.ον_αρ();
    αυτ stem = p.βάσ_ον();
    αυτ ext = p.επέκ_αρ();
    αυτ parent = p.γον_διαδ();
    τυπ::έξ_κ << parent.διαδ_συμ() << ' ' << name.διαδ_συμ() << ' '
              << stem.διαδ_συμ() << ' ' << ext.διαδ_συμ() << '\n';
}
