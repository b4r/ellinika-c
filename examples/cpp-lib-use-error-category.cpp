#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ τυπ::κατ_σφ& portable = τυπ::γεν_κατσ();
    τυπ::κωδ_σφαλ a(1, portable), b(1, τυπ::συσ_κατσ());
    τυπ::έξ_κ << (a != b) << '\n';
}
