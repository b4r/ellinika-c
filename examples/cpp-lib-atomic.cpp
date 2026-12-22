#include <iostream>
#include <atomic>
#include <thread>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> count{40};
    αυτ step = [&count] { count.fetch_add(1, τυπ::χαλαρ_μν); };
    τυπ::νήμα worker(step);
    step();
    worker.join();
    τυπ::έξ_κ << count.load() << '\n';
}
