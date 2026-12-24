#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_λογικ ready{ψευδές};
    λογικ before = ready.exchange(αληθές);
    τυπ::έξ_κ << before << ' ' << ready.load() << '\n';
}
