#include <clocale>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αν (!τυπ::ορ_τοπ_πρ(LC_NUMERIC, nullptr)) επίστ 1;
    σταθ τυπ::τύπ_συμβ_τοπ* p = τυπ::συμβ_τοπ();
    τυπ::έξ_κ << (p->decimal_point) << '\n';
}
