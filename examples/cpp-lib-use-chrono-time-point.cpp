#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Point = τυπ::χρ_στιγ<τυπ::ρολ_συσ, τυπ::χιλ_δευτ>;
    Point p{τυπ::χιλ_δευτ{42001}};
    αυτ seconds = τυπ::μετ_στιγ<τυπ::δευτ_χρ>(p);
    τυπ::έξ_κ << seconds.time_since_epoch().count() << '\n';
}
