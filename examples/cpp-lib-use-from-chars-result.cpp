#include <charconv>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ text[] = "42.0 kg";
    διπ n = 0;
    τυπ::απ_αν_χαρ result = τυπ::χαρ_σε_αρ(
        text, text + μγθ(text) - 1, n, τυπ::μορ_αρ_χαρ::fixed);
    αν (result.ec != τυπ::γεν_σφ{}) επίστ 1;
    τυπ::έξ_κ << n << result.ptr << '\n';
}
