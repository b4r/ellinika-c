#include <iterator>
#include <deque>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ουρ_2<ακ> q;
    χρήση D = τυπ::ουρ_2<ακ>;
    τυπ::επ_εισ_τε<D> back(q);
    *back = 2;
    τυπ::επ_εισ_αρ<D> front = τυπ::εισγ_αρ(q);
    *front = 30;
    τυπ::επ_εισγ<D> mid = τυπ::εισγ_θ(q, q.begin() + 1);
    *mid = 10;
    τυπ::έξ_κ << q[0] + q[1] + q[2] << '\n';
}
