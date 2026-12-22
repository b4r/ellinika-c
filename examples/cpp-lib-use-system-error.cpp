#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ ec = τυπ::δημ_κσ(τυπ::γεν_σφ::permission_denied);
    δοκ {
        ρίξε τυπ::σφ_συσ(ec, "read");
    } πιάσε (σταθ τυπ::σφ_συσ& error) {
        τυπ::έξ_κ << (error.code() == ec) << '\n';
    }
}
