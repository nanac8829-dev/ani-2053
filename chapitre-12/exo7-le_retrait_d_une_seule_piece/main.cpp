#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Modification {
    std::string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;

    int risque() const { return contacts + touchees; }
    const char* verdict() const { return touchees == 0 ? "AJOUT" : "MODIFICATION"; }
};

// Lit les lignes une par une et remplit la liste des modifications.
class Lecteur {
public:
    void lire(const std::string& ligne) {
        if (ligne.empty()) {
            return;
        }
        if (ligne.compare(0, 6, "PATCH ") == 0) {
            nouvelleModification(ligne);
        } else if (ligne.compare(0, 8, "FICHIER ") == 0) {
            nouveauFichier(ligne);
        } else if (!modifications_.empty()) {
            ligneDeFichier(ligne[0]);
        }
    }

    const std::vector<Modification>& modifications() const { return modifications_; }

private:
    void nouvelleModification(const std::string& ligne) {
        std::istringstream flux(ligne);
        std::string mot;
        Modification m;
        flux >> mot >> m.nom;
        modifications_.push_back(m);
        existant_ = false;
        dansBloc_ = false;
    }

    void nouveauFichier(const std::string& ligne) {
        std::istringstream flux(ligne);
        std::string mot;
        std::string nom;
        std::string genre;
        flux >> mot >> nom >> genre;
        existant_ = (genre == "EXISTANT");
        dansBloc_ = false;
    }

    void ligneDeFichier(char signe) {
        Modification& m = modifications_.back();
        if (signe == '=') {
            dansBloc_ = false;
            return;
        }
        if (signe != '+' && signe != '-') {
            return;
        }
        m.lignes++;
        if (!existant_) {
            return;
        }
        if (!dansBloc_) {
            m.contacts++;
            dansBloc_ = true;
        }
        if (signe == '-') {
            m.touchees++;
        }
    }

    std::vector<Modification> modifications_;
    bool existant_ = false;
    bool dansBloc_ = false;
};

int main() {
    Lecteur lecteur;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        lecteur.lire(ligne);
    }

    const std::vector<Modification>& liste = lecteur.modifications();
    if (liste.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }

    size_t plusSur = 0;
    size_t plusCourt = 0;
    for (size_t i = 0; i < liste.size(); i++) {
        const Modification& m = liste[i];
        std::cout << m.nom << " LIGNES " << m.lignes << " CONTACTS "
                  << m.contacts << " TOUCHEES " << m.touchees << " RISQUE "
                  << m.risque() << " VERDICT " << m.verdict() << "\n";
        if (m.risque() < liste[plusSur].risque()) {
            plusSur = i;
        }
        if (m.lignes < liste[plusCourt].lignes) {
            plusCourt = i;
        }
    }
    std::cout << "LE_PLUS_SUR " << liste[plusSur].nom << "\n";
    std::cout << "LE_PLUS_COURT " << liste[plusCourt].nom << "\n";
    return 0;
}