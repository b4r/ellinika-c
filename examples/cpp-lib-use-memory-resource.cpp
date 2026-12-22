#include <memory_resource>
#include <vector>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    alignas(ακ) χαρ buf[1024];
    τυπ::μον_πόρ pool(buf, μγθ buf, τυπ::μηδ_πόρ());
    τυπ::πόρ_μν* res = &pool;
    τυπ::πολ_εκχ<ακ> alloc(res);
    τυπ::διάν<ακ, decltype(alloc)> v(alloc);
    v.push_back(42);
    τυπ::έξ_κ << (v.front()) << '\n';
}
