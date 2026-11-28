#include <iostream>
#include <string>
#include <vector>

struct Evenement {
    long long seconde;
    std::string quoi;
};

// La glue de l'outil, avec le composant de sauvegarde automatique dedans.
class Seance {
public:
    Seance(bool naif, long long intervalle, const std::string& document)
        : naif_(naif),
          intervalle_(intervalle),
          document_(document),
          courant_(document) {}

    void change() {
        total_++;
        change_ = true;
        etoile_ = true;
    }

    void enregistrer(long long t) {
        ecrire(t, "MANUEL", courant_);
        etoile_ = false;
        change_ = false;
        ecoule_ = 0;
    }

    void tick() { ecoule_++; }

    bool doitSauver() const { return change_ && ecoule_ >= intervalle_; }

    void secours(long long t) {
        std::string chemin = courant_ + ".auto";
        ecrire(t, "AUTO", chemin);
        if (naif_) {
            courant_ = chemin;
            etoile_ = false;
        }
        change_ = false;
        ecoule_ = 0;
    }

    // Avance de "gap" secondes sans evenement, a partir de la seconde t.
    // Renvoie la derniere seconde atteinte.
    long long avancerSansEvenement(long long t, long long gap) {
        if (change_ && intervalle_ - ecoule_ <= gap) {
            long long k = intervalle_ - ecoule_;
            t += k;
            ecoule_ += k;
            secours(t);
            gap -= k;
        }
        ecoule_ += gap;
        return t + gap;
    }

    void afficherFin(long long t) const {
        std::cout << "FIN " << t << "\n";
        std::cout << "CHEMIN_COURANT " << courant_ << "\n";
        std::cout << "ETOILE " << (etoile_ ? "OUI" : "NON") << "\n";
        std::cout << "DOCUMENT " << dansDocument_ << " SUR " << total_ << "\n";
        std::cout << "HORS_DOCUMENT " << total_ - dansDocument_ << "\n";
    }

private:
    void ecrire(long long t, const std::string& genre, const std::string& chemin) {
        std::cout << t << " " << genre << " " << chemin << " " << total_ << "\n";
        if (chemin == document_) {
            dansDocument_ = total_;
        }
    }

    bool naif_;
    long long intervalle_;
    std::string document_;
    std::string courant_;
    long long ecoule_ = 0;
    long long total_ = 0;
    long long dansDocument_ = 0;
    bool change_ = false;
    bool etoile_ = false;
};

// Rejoue les evenements d'une seconde. Renvoie vrai si c'etait un FIN.
bool jouerEvenements(Seance& seance, const std::vector<Evenement>& evenements,
                     size_t& indice, long long t) {
    while (indice < evenements.size() && evenements[indice].seconde == t) {
        const std::string& quoi = evenements[indice].quoi;
        if (quoi == "FIN") {
            return true;
        }
        if (quoi == "CHANGE") {
            seance.change();
        } else if (quoi == "CTRL_S") {
            seance.enregistrer(t);
        }
        indice++;
    }
    return false;
}

void rejouer(Seance& seance, const std::vector<Evenement>& evenements) {
    size_t indice = 0;
    long long t = 0;
    while (true) {
        if (jouerEvenements(seance, evenements, indice, t)) {
            seance.afficherFin(t);
            return;
        }
        if (t >= 1) {
            seance.tick();
            if (seance.doitSauver()) {
                seance.secours(t);
            }
        }
        if (indice >= evenements.size()) {
            seance.afficherFin(t);
            return;
        }
        long long gap = evenements[indice].seconde - t - 1;
        if (gap > 0) {
            t = seance.avancerSansEvenement(t, gap);
        }
        t++;
    }
}

int main() {
    std::string mot;
    std::string mode;
    std::string document;
    long long intervalle = 1;
    std::cin >> mot >> mode;
    std::cin >> mot >> intervalle;
    std::cin >> mot >> document;

    std::vector<Evenement> evenements;
    Evenement e;
    while (std::cin >> e.seconde >> e.quoi) {
        evenements.push_back(e);
    }

    Seance seance(mode == "NAIF", intervalle, document);
    rejouer(seance, evenements);
    return 0;
}