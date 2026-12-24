#include <semaphore>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::δυαδ_σημ permit{0};
    αν (permit.δοκ_άδ()) επίστ 1;
    permit.παρ_ιδ();
    permit.πάρε_άδ();
    τυπ::έξ_κ << 42 << '\n';
}
