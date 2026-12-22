#include <cfenv>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::περιβ_πραγ saved{};
    αν (τυπ::β_κδ_φύλ(&saved)) επίστ 1;
    ακ status = τυπ::β_κδ_έγ(0);
    αν (τυπ::β_κδ_ενπερ(&saved)) επίστ 1;
    τυπ::έξ_κ << (status == 0) << '\n';
}
