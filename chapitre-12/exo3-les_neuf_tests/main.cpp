#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using Fautes = std::set<std::string>;

// Le composant, avec ses fautes possibles. Chaque faute change un seul endroit.
class Autosave {
public:
    Autosave(long long intervalle, const Fautes& fautes)
        : intervalle_(intervalle), fautes_(fautes), ecoule_(0), change_(false) {}

    void touch() {
        change_ = true;
        if (a("DEPUIS_MODIF")) {
            ecoule_ = 0;
        }
    }

    bool tick(long long d) {
        if (a("ZERO_IGNORE") && d <= 0) {
            return false;
        }
        if (d > 0 || a("NEGATIF_COMPTE")) {
            ecoule_ += d;
        }
        if (!a("SANS_SALETE") && !change_) {
            return false;
        }
        if (a("STRICT")) {
            return ecoule_ > intervalle_;
        }
        return ecoule_ >= intervalle_;
    }

    void saved() {
        if (!a("SAVED_GARDE_SALETE")) {
            change_ = false;
        }
        if (!a("SAVED_GARDE_TEMPS")) {
            ecoule_ = 0;
        }
    }

    std::string secours(const std::string& doc) const {
        if (a("SECOURS_FIXE")) {
            return "secours.nkref.auto";
        }
        if (a("SECOURS_EST_DOC")) {
            return doc;
        }
        if (doc.empty()) {
            if (a("SANS_NOM_VIDE")) {
                return "";
            }
            return "planche-sans-nom.nkref.auto";
        }
        return doc + ".auto";
    }

private:
    bool a(const std::string& faute) const { return fautes_.count(faute) > 0; }

    long long intervalle_;
    Fautes fautes_;
    long long ecoule_;
    bool change_;
};

// Vrai si aucun des k appels de Tick(1) ne repond vrai.
bool jamaisVrai(Autosave& composant, int k) {
    for (int i = 0; i < k; i++) {
        if (composant.tick(1)) {
            return false;
        }
    }
    return true;
}

std::vector<int> passerLesTests(const Fautes& fautes) {
    const std::string doc = "D:/planches/personnages.nkref";
    std::vector<int> echecs;

    Autosave c1(60, fautes);
    if (!jamaisVrai(c1, 3600)) {
        echecs.push_back(1);
    }

    Autosave c2(60, fautes);
    c2.touch();
    if (!jamaisVrai(c2, 59)) {
        echecs.push_back(2);
    }
    if (!c2.tick(1)) {
        echecs.push_back(3);
    }

    Autosave c4(60, fautes);
    c4.touch();
    for (int i = 0; i < 60; i++) {
        c4.tick(1);
    }
    c4.saved();
    if (!jamaisVrai(c4, 120)) {
        echecs.push_back(4);
    }
    c4.touch();
    if (!c4.tick(0)) {
        echecs.push_back(5);
    }

    Autosave c6(10, fautes);
    c6.touch();
    c6.saved();
    if (!jamaisVrai(c6, 100)) {
        echecs.push_back(6);
    }

    Autosave c7(60, fautes);
    if (c7.secours(doc) == doc) {
        echecs.push_back(7);
    }
    if (c7.secours(doc).compare(0, doc.size(), doc) != 0) {
        echecs.push_back(8);
    }
    if (c7.secours("").empty()) {
        echecs.push_back(9);
    }
    return echecs;
}

int main() {
    std::string ligne;
    int detectes = 0;
    int nonDetectes = 0;
    std::vector<std::string> angleMort;

    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string nom;
        if (!(flux >> nom)) {
            continue;
        }
        Fautes fautes;
        std::string mot;
        while (flux >> mot) {
            if (mot != "AUCUN") {
                fautes.insert(mot);
            }
        }

        std::vector<int> echecs = passerLesTests(fautes);
        if (echecs.empty()) {
            std::cout << nom << " PASSE\n";
            if (!fautes.empty()) {
                nonDetectes++;
                angleMort.push_back(nom);
            }
        } else {
            std::cout << nom << " ECHOUE";
            for (int numero : echecs) {
                std::cout << " " << numero;
            }
            std::cout << "\n";
            detectes++;
        }
    }

    std::cout << "DETECTES " << detectes << "\n";
    std::cout << "NON_DETECTES " << nonDetectes << "\n";
    std::cout << "ANGLE_MORT";
    if (angleMort.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : angleMort) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";
    return 0;
}