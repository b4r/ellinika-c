#include <iomanip>
#include <sstream>
#include <locale>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμφ_ροή data;
    data.imbue(τυπ::τοπ_ρυθμ_κ::classic());
    data << τυπ::γρ_χρημ(42.0L);
    μακ διπ units{};
    αν (!(data >> τυπ::αν_χρημ(units))) επίστ 1;
    τυπ::έξ_κ << units << '\n';
}
