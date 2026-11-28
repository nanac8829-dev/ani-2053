#include <iostream>
#include <string>
#include <vector>

struct Preuve {
    std::string nom;
    int cout;
    bool reussie;
    std::string resultat;
};

Preuve preuveCompilation(long long avant, long long apres) {
    if (apres <= avant) {
        return {"COMPILATION", 30, true, "OK"};
    }
    return {"COMPILATION", 30, false, "ECHEC +" + std::to_string(apres - avant)};
}

Preuve preuveTests(long long total, long long echecs) {
    if (total == 0) {
        return {"TESTS", 60, false, "ECHEC AUCUN_TEST"};
    }
    if (echecs > 0) {
        return {"TESTS", 60, false, "ECHEC " + std::to_string(echecs)};
    }
    return {"TESTS", 60, true, "OK " + std::to_string(total)};
}

Preuve preuveCaptures(const std::vector<std::string>& avant,
                      const std::vector<std::string>& apres) {
    long long differences = 0;
    size_t premiereLigne = 0;
    size_t premiereColonne = 0;
    for (size_t l = 0; l < avant.size(); l++) {
        for (size_t c = 0; c < avant[l].size(); c++) {
            if (avant[l][c] != apres[l][c]) {
                if (differences == 0) {
                    premiereLigne = l + 1;
                    premiereColonne = c + 1;
                }
                differences++;
            }
        }
    }
    if (differences == 0) {
        return {"CAPTURES", 180, true, "OK"};
    }
    return {"CAPTURES", 180, false,
            "ECHEC " + std::to_string(differences) + " " +
                std::to_string(premiereLigne) + " " +
                std::to_string(premiereColonne)};
}

Preuve preuveUsage(const std::string& compteRendu) {
    if (compteRendu == "RAS") {
        return {"USAGE", 600, true, "OK"};
    }
    return {"USAGE", 600, false, "ECHEC"};
}

std::vector<std::string> lireCapture(int h) {
    std::vector<std::string> capture(h);
    for (int i = 0; i < h; i++) {
        std::cin >> capture[i];
        // Une ligne manquante ne doit pas faire sortir des bornes.
    }
    return capture;
}

int main() {
    std::string mot;
    long long avertAvant = 0, avertApres = 0;
    long long total = 0, echecs = 0;
    int h = 0, w = 0;
    std::string usage;

    std::cin >> mot >> avertAvant >> avertApres;
    std::cin >> mot >> total >> echecs;
    std::cin >> mot >> h >> w;
    std::vector<std::string> avant = lireCapture(h);
    std::vector<std::string> apres = lireCapture(h);
    std::cin >> mot >> usage;

    std::vector<Preuve> preuves;
    preuves.push_back(preuveCompilation(avertAvant, avertApres));
    preuves.push_back(preuveTests(total, echecs));
    preuves.push_back(preuveCaptures(avant, apres));
    preuves.push_back(preuveUsage(usage));

    int cout_total = 0;
    int tombee = 0;
    for (size_t i = 0; i < preuves.size(); i++) {
        std::cout << i + 1 << " " << preuves[i].nom << " ";
        if (tombee != 0) {
            std::cout << "NON_JOUEE\n";
            continue;
        }
        std::cout << preuves[i].resultat << "\n";
        cout_total += preuves[i].cout;
        if (!preuves[i].reussie) {
            tombee = static_cast<int>(i) + 1;
        }
    }

    std::cout << "COUT " << cout_total << "\n";
    if (tombee == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << tombee << "\n";
    }
    return 0;
}