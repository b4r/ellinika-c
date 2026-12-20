#include <iostream>
#include <map>
#include <set>
#include <utility>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ζεύγ<ακ, ακ> item = τυπ::φτ_ζεύγ(7, 18);
    τυπ::χάρτης<ακ, ακ> scores;
    scores[item.first] = item.second;
    τυπ::σύν_ταξ<ακ> keys{7, 7};
    τυπ::έξ_κ << scores.at(7) << ' ' << keys.size() << '\n';
}
