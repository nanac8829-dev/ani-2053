#include <iostream>
#include <string>

// Composant pur : il decide, il n'ecrit jamais.
class Autosave {
public:
    explicit Autosave(long long intervalle)
        : intervalle_(intervalle), ecoule_(0), change_(false) {}

    void touch() { change_ = true; }

    void tick(long long d) {
        if (d > 0) {
            ecoule_ += d;
        }
    }

    bool doitSauver() const { return change_ && ecoule_ >= intervalle_; }

    void saved() {
        change_ = false;
        ecoule_ = 0;
    }

    bool enAttente() const { return change_; }

private:
    long long intervalle_;
    long long ecoule_;
    bool change_;
};

// Glue : elle tient l'instant, le disque et les compteurs.
struct Glue {
    Autosave autosave;
    long long instant = 0;
    bool disqueOk = true;
    int sauvegardes = 0;
    int echecs = 0;

    explicit Glue(long long intervalle) : autosave(intervalle) {}

    void ecrireSecours() {
        if (disqueOk) {
            std::cout << instant << " SECOURS\n";
            sauvegardes++;
            autosave.saved();
        } else {
            std::cout << instant << " ECHEC\n";
            echecs++;
        }
    }

    void ecrireManuelle() {
        if (disqueOk) {
            std::cout << instant << " MANUELLE\n";
            autosave.saved();
        } else {
            std::cout << instant << " MANUELLE_ECHEC\n";
            echecs++;
        }
    }

    void tick(long long d) {
        if (d > 0) {
            instant += d;
        }
        autosave.tick(d);
        if (autosave.doitSauver()) {
            ecrireSecours();
        }
    }
};

std::string nomSecours(const std::string& chemin) {
    if (chemin == "-") {
        return "planche-sans-nom.nkref.auto";
    }
    return chemin + ".auto";
}

void traiter(Glue& glue, const std::string& commande) {
    if (commande == "TOUCH") {
        glue.autosave.touch();
    } else if (commande == "TICK") {
        long long d = 0;
        std::cin >> d;
        glue.tick(d);
    } else if (commande == "CTRL_S") {
        glue.ecrireManuelle();
    } else if (commande == "DISQUE") {
        std::string etat;
        std::cin >> etat;
        glue.disqueOk = (etat == "OK");
    }
}

int main() {
    std::string mot;
    std::string chemin;
    long long intervalle = 1;
    std::cin >> mot >> intervalle >> mot >> chemin;

    Glue glue(intervalle);

    std::string commande;
    while (std::cin >> commande) {
        traiter(glue, commande);
    }

    std::cout << "SAUVEGARDES " << glue.sauvegardes << "\n";
    std::cout << "ECHECS " << glue.echecs << "\n";
    std::cout << "EN_ATTENTE " << (glue.autosave.enAttente() ? "OUI" : "NON")
              << "\n";
    std::cout << "SECOURS_NOM " << nomSecours(chemin) << "\n";
    return 0;
}