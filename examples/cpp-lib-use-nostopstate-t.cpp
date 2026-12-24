#include <stop_token>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_χωρ_διακ tag = τυπ::χωρ_διακ;
    τυπ::πηγ_διακ source(tag);
    τυπ::έξ_κ << (!source.stop_possible() && !source.request_stop()) << '\n';
}
