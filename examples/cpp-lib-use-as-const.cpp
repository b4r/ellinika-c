#include <utility>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Ref = τύπ_εκφ(τυπ::ως_σταθ(τυπ::υποθ_τιμ<ακ&>()));
    στ_βεβ(τυπ::ίδ_τύπ<Ref, σταθ ακ&>);
    ακ n = 40;
    Ref view = τυπ::ως_σταθ(n);
    n += 2;
    τυπ::έξ_κ << view << '\n';
}
