#include <utility>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Item {
    Item(σταθ Item&) = προεπ;
    Item(Item&&) χωρ_εξ(ψευδές);
};

ακ κύρια() {
    χρήση Ref = τύπ_εκφ(τυπ::μετακ_ασφ(τυπ::υποθ_τιμ<Item&>()));
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Ref, σταθ Item&> << '\n';
}
