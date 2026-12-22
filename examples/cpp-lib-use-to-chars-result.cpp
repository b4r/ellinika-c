#include <charconv>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf[2];
    τυπ::απ_γρ_χαρ result = τυπ::αρ_σε_χαρ(buf, buf + 2, 42);
    αν (result.ec != τυπ::γεν_σφ{}) επίστ 1;
    τυπ::έξ_κ.write(buf, result.ptr - buf) << '\n';
}
