#include <charconv>
#include <iostream>
#include <string_view>
#include <system_error>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    για (τυπ::όψη_συμβ text : {"42", "42x"}) {
        ακ n = 0;
        σταθ χαρ* last = text.data() + text.size();
        αυτ parsed = τυπ::χαρ_σε_αρ(text.data(), last, n);
        αν (parsed.ec != τυπ::γεν_σφ{} || parsed.ptr != last) {
            τυπ::έξ_κ << "invalid\n";
            συνέχισε;
        }
        χαρ buffer[8];
        αυτ out = τυπ::αρ_σε_χαρ(buffer, buffer + 8, n);
        αν (out.ec != τυπ::γεν_σφ{}) επίστ 1;
        τυπ::έξ_κ.write(buffer, out.ptr - buffer) << ' ';
    }
}
