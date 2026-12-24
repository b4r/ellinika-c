#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ ec = τυπ::δημ_κσ(τυπ::γεν_σφ::permission_denied);
    τυπ::εξ_σαρ error("copy", "from", "to", ec);
    τυπ::έξ_κ << (error.path1() == "from" && error.path2() == "to" && error.code() == ec) << '\n';
}
