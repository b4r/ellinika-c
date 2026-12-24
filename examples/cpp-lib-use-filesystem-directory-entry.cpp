#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ ec;
    τυπ::επαν_κατ it(".", τυπ::επιλ_κατ::none, ec);
    αν (ec) επίστ 1;
    αν (it != τυπ::επαν_κατ{}) {
        σταθ τυπ::καταχ_κατ& entry = *it;
        αν (entry.path().filename().empty()) επίστ 1;
    }
    τυπ::έξ_κ << "ok" << '\n';
}
