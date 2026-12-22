#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Base { εικ ~Base() = default; };
δομή Item : Base { ακ value = 42; };

ακ κύρια() {
    αυτ obj = τυπ::φτ_κοιν<Item>();
    αυτ base = τυπ::στατ_κοιν<σταθ Base>(obj);
    αυτ item = τυπ::δυν_κοιν<σταθ Item>(base);
    αυτ ptr = τυπ::σταθ_κοιν<Item>(item);
    αυτ raw = τυπ::ερμ_κοιν<απρ χαρ>(ptr);
    τυπ::έξ_κ << (raw ? ptr->value : 0) << '\n';
}
