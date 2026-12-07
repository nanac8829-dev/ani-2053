#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>

int main() {
    std::vector<std::string> ordre;                 // membres dans l'ordre de première déclaration
    std::set<std::string> declares;                 // pour ne pas déclarer deux fois
    std::map<std::string, std::string> ecriture;    // membre -> lieu de sa première écriture
    std::set<std::string> lus;                      // membres lus directement
    std::vector<std::pair<std::string, std::string>> getters; // (getter, membre)
    std::set<std::string> appeles;                  // getters appelés
    int ignores = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string lieu, genre;
        if (!(flux >> lieu >> genre)) continue;     // ligne vide : on saute

        if (genre == "COMMENTE") {
            ignores++;                              // ignorée entièrement
        } else if (genre == "DECL") {
            std::string m;
            flux >> m;
            if (declares.insert(m).second) ordre.push_back(m);
        } else if (genre == "ECRIT") {
            std::string m;
            flux >> m;
            // On garde seulement la première écriture rencontrée dans l'entrée.
            if (ecriture.find(m) == ecriture.end()) ecriture[m] = lieu;
        } else if (genre == "LU") {
            std::string m;
            flux >> m;
            lus.insert(m);
        } else if (genre == "GETTER") {
            std::string g, m;
            flux >> g >> m;
            getters.push_back({g, m});
        } else if (genre == "APPEL") {
            std::string g;
            flux >> g;
            appeles.insert(g);
        }
    }

    // Un membre est lu par un getter si l'un de ses getters est appelé.
    std::set<std::string> lusParGetter;
    for (const auto& gm : getters) {
        if (appeles.count(gm.first)) lusParGetter.insert(gm.second);
    }

    int morts = 0;
    for (const std::string& m : ordre) {
        auto it = ecriture.find(m);
        if (it == ecriture.end()) {
            std::cout << m << " JAMAIS_ECRIT\n";
        } else if (lus.count(m) || lusParGetter.count(m)) {
            std::cout << m << " VIVANT\n";
        } else {
            std::cout << m << " MORT " << it->second << "\n";
            morts++;
        }
    }

    std::cout << "MORTS " << morts << "\n";
    std::cout << "IGNORES " << ignores << "\n";
    return 0;
}