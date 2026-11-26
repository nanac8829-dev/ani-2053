#include <iostream>
#include <string>
#include <vector>
#include <set>

int main() {
    std::vector<std::string> avant;
    std::set<std::string> avantSet, corrige, apres;

    std::string mot;
    int n;
    while (std::cin >> mot >> n) {
        for (int i = 0; i < n; ++i) {
            std::string cle;
            std::cin >> cle;
            if (mot == "AVANT") {
                avant.push_back(cle);
                avantSet.insert(cle);
            } else if (mot == "CORRIGE") {
                corrige.insert(cle);
            } else if (mot == "APRES") {
                apres.insert(cle);
            }
        }
    }

    long long v = 0, f = 0, o = 0, nouvelles = 0;
    for (size_t i = 0; i < avant.size(); ++i) {
        const std::string& cle = avant[i];
        const char* cat;
        if (corrige.count(cle)) {
            cat = "DEVENUE_FAUSSE";
            ++f;
        } else if (apres.count(cle)) {
            cat = "ENCORE_VRAIE";
            ++v;
        } else {
            cat = "OUBLIEE";
            ++o;
        }
        std::cout << (i + 1) << " " << cle << " " << cat << "\n";
    }

    for (const std::string& cle : apres) {
        if (!avantSet.count(cle)) ++nouvelles;
    }

    long long part = (v + o == 0) ? 0 : (100 * o) / (v + o);

    std::cout << "VRAIES " << v << "\n";
    std::cout << "FAUSSES " << f << "\n";
    std::cout << "OUBLIEES " << o << "\n";
    std::cout << "NOUVELLES " << nouvelles << "\n";
    std::cout << "PART_OUBLIEE " << part << "\n";
    return 0;
}