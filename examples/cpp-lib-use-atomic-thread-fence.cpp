#include <atomic>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<λογικ> ready{ψευδές};
    ακ data = 0;
    τυπ::νήμα worker([&] {
        data = 42;
        τυπ::β_ατ_φρν(τυπ::δημ_μν);
        ready.store(αληθές, τυπ::χαλαρ_μν);
    });
    όσο (!ready.load(τυπ::χαλαρ_μν)) τυπ::παραχ_νημ();
    τυπ::β_ατ_φρν(τυπ::αποκτ_μν);
    ακ result = data;
    worker.join();
    τυπ::έξ_κ << result << '\n';
}
