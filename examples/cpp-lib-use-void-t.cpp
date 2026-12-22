#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { χρήση item = ακ; };
πρότ<κλ T, κλ = κενό>
δομή HasItem : τυπ::τ_ψευδ {};
πρότ<κλ T>
δομή HasItem<T, τυπ::τ_κεν<ον_τύπ T::item>> : τυπ::τ_αληθ {};

ακ κύρια() {
    τυπ::έξ_κ << HasItem<Box>::value << ' ' << HasItem<ακ>::value << '\n';
}
