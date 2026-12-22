#include <scoped_allocator>
#include <vector>
#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση A = τυπ::προσ_εκχ<std::allocator<ακ>>;
    τυπ::διάν<ακ, A> v{40, 2};
    τυπ::έξ_κ << (v[0] + v[1]) << '\n';
}
