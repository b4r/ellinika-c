#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

κλ Score {
ιδιωτ:
    ακ value;
    μεταβλ ακ reads = 0;
δημ:
    ρητός Score(ακ n) : value(n) {}
    ακ τελεστ()() σταθ χωρ_εξ {
        ++reads;
        επίστ αυτό->value;
    }
    φίλος ακ calls(σταθ Score& s) { επίστ s.reads; }
};

ακ κύρια() {
    σταθ Score score{42};
    τυπ::έξ_κ << score() << ' ' << calls(score) << '\n';
}
