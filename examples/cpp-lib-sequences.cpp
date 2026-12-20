#include <deque>
#include <forward_list>
#include <iostream>
#include <list>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ουρ_2<ακ> a{4};
    τυπ::διπ_λίστ<ακ> b{5};
    τυπ::απλ_λίστ<ακ> c{6};
    a.push_front(1);
    b.push_front(2);
    c.push_front(3);
    τυπ::έξ_κ << a.front() << ' ' << b.front()
              << ' ' << c.front() << '\n';
}
