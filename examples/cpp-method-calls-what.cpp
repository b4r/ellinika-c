#include <system_error>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::σφ_συσ problem(τυπ::δημ_κσ(τυπ::γεν_σφ::invalid_argument));
    αυτ ec = problem.κωδ_εξ();
    αυτ detail = ec.μην_κσ();
    αν (detail.είν_άδ() || !problem.περιγ_εξ()) επίστ 1;
    αν (ec.κατ_κωδ() != τυπ::γεν_κατσ()) επίστ 1;
    τυπ::έξ_κ << (ec.προεπ_σσ() == τυπ::γεν_σφ::invalid_argument) << '\n';
}
