#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

κλάση Counter {
    ιδιωτικό:
        ακ value = 0;
    δημόσιο:
        κενό next() { ++value; }
        ακ read() σταθερός { επέστρεψε value; }
};

ακ κύρια() {
    Counter counter;
    counter.next();
    counter.next();
    έξ_κ << counter.read() << '\n';
}
