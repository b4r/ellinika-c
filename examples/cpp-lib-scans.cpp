#include <numeric>
#include <functional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{10, 20, 12}, x[3], y[3];
    τυπ::συμπ_σάρ(a, a+3, x);
    τυπ::αποκ_σάρ(a, a+3, y, 0);
    ακ total = τυπ::ανγ_ευρ(a, a+3, 0);
    αν (x[2] != total || y[2] != 30) επίστ 1;
    τυπ::έξ_κ << (τυπ::μετ_ανγ(a, a+3, 0, std::plus<ακ>{}, [](ακ i){ επίστ i; })) << '\n';
}
