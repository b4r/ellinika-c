#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αρ_εμφ_η pick = τυπ::δευ[2];
    τυπ::αρ_εμφ_μ rule = τυπ::ιαν / pick;
    τυπ::αρ_εμφ_με when = τυπ::ημ_έτος{2024} / rule;
    αν (!when.ok()) επίστ 1;
    τυπ::ημ_πλήρ date{τυπ::ημ_συσ{when}};
    τυπ::έξ_κ << στατ_μετ<απρ>(date.day()) << '\n';
}
