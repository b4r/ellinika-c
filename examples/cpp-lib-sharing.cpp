#include <iostream>
#include <memory>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ασθ_δείκ<ακ> observer;
    {
        τυπ::κοιν_δείκ<ακ> owner = τυπ::φτ_κοιν<ακ>(7);
        observer = owner;
        αυτ held = observer.lock();
        αν (!held) επίστ 1;
        τυπ::έξ_κ << *held << ' ';
    }
    τυπ::έξ_κ << observer.expired() << '\n';
}
