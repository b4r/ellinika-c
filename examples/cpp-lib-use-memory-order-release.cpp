#include <atomic>
#include <thread>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ payload = 0;
    τυπ::ατομ_τιμ<λογικ> ready{ψευδές};
    τυπ::νήμα writer([&] {
        payload = 42;
        ready.store(αληθές, τυπ::δημ_μν);
    });
    όσο (!ready.load(τυπ::αποκτ_μν)) τυπ::παραχ_νημ();
    ακ result = payload;
    writer.join();
    τυπ::έξ_κ << result << '\n';
}
