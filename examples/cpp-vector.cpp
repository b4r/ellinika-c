#include <iostream>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακέραιος κύρια() {
    σταθερός διάνυσμα<ακέραιος> values{2, 4, 6};
    ακέραιος sum = 0;
    για (αυτόματος n : values) {
        sum += n;
    }
    ροή_εξόδου << sum << '\n';
}
