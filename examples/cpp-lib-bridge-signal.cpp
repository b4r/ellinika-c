#include <csignal>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ old = τυπ::β_όρ_σήμ(SIGINT, SIG_IGN);
    αν (old == SIG_ERR) επίστ 1;
    ακ status = τυπ::β_στείλε_σ(SIGINT);
    αν (τυπ::β_όρ_σήμ(SIGINT, old) == SIG_ERR) επίστ 1;
    τυπ::έξ_κ << (status == 0) << '\n';
}
