#include <stop_token>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::πηγ_διακ src;
    τυπ::διακρ_διακ token = src.get_token();
    ακ n = 0;
    τυπ::συν_διακ on_stop(token, [&]{ ++n; });
    src.request_stop();
    τυπ::έξ_κ << (n == 1 && token.stop_requested()) << '\n';
}
