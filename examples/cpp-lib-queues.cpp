#include <initializer_list>
#include <iostream>
#include <queue>
#include <stack>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ουρά<ακ> line;
    τυπ::στοίβα<ακ> pile;
    τυπ::ουρ_πρ<ακ> urgent;
    για (ακ n : {2, 9, 1}) {
        line.push(n);
        pile.push(n);
        urgent.push(n);
    }
    τυπ::έξ_κ << line.front() << ' ' << pile.top()
              << ' ' << urgent.top() << '\n';
}
