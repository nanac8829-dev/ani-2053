#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Entree {
    std::string nom;
    int valeur;
    int cout;
    std::string etiquette;
    std::string genre;
    std::string cible;
    int ordre;
    bool gardee;
    std::string raison;
    int cas;
    int rang;
};

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<Entree> v;
    std::map<std::string, int> index;

    for (int i = 0; i < n; i++) {
        Entree e;
        e.valeur = 0;
        e.cout = 0;
        e.ordre = i;
        e.gardee = true;
        e.cas = 0;
        e.rang = 0;
        std::cin >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
        if (e.genre == "SOCLE") {
            std::cin >> e.cible;
        }
        if (e.genre == "REECRITURE") {
            e.gardee = false;
            e.raison = "reecriture";
        } else if (e.genre == "CHOIX") {
            e.gardee = false;
            e.raison = "choix";
        } else if (e.etiquette == "-") {
            e.gardee = false;
            e.raison = "sans_etiquette";
        }
        index[e.nom] = (int)v.size();
        v.push_back(e);
    }

    std::vector<int> valeurs(v.size());
    for (size_t i = 0; i < v.size(); i++) {
        valeurs[i] = v[i].valeur;
    }
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].gardee && v[i].genre == "SOCLE") {
            std::map<std::string, int>::iterator it = index.find(v[i].cible);
            if (it != index.end()) {
                const Entree& c = v[it->second];
                if (c.gardee && c.genre == "MANQUE") {
                    valeurs[i] = std::max(v[i].valeur, c.valeur);
                }
            }
        }
    }

    std::vector<int> gardees;
    for (size_t i = 0; i < v.size(); i++) {
        if (!v[i].gardee) {
            continue;
        }
        bool forte = valeurs[i] >= 3;
        bool haut = v[i].cout >= 3;
        if (forte && !haut) {
            v[i].cas = 0;
        } else if (forte && haut) {
            v[i].cas = 1;
        } else if (!forte && !haut) {
            v[i].cas = 2;
        } else {
            v[i].cas = 3;
        }
        if (v[i].etiquette == "MESUREE") {
            v[i].rang = 0;
        } else if (v[i].etiquette == "OBSERVEE") {
            v[i].rang = 1;
        } else {
            v[i].rang = 2;
        }
        gardees.push_back((int)i);
    }

    std::sort(gardees.begin(), gardees.end(), [&](int a, int b) {
        if (v[a].cas != v[b].cas) {
            return v[a].cas < v[b].cas;
        }
        if (v[a].rang != v[b].rang) {
            return v[a].rang < v[b].rang;
        }
        if (valeurs[a] != valeurs[b]) {
            return valeurs[a] > valeurs[b];
        }
        if (v[a].cout != v[b].cout) {
            return v[a].cout < v[b].cout;
        }
        return v[a].ordre < v[b].ordre;
    });

    const char* noms[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "ON_NE_LE_FAIT_PAS"};
    bool refuse = false;
    for (size_t k = 0; k < gardees.size(); k++) {
        const Entree& e = v[gardees[k]];
        std::cout << noms[e.cas] << " " << e.nom << " " << e.etiquette << "\n";
        if (e.cas == 3) {
            refuse = true;
        }
    }
    for (size_t i = 0; i < v.size(); i++) {
        if (!v[i].gardee) {
            std::cout << "HORS_LISTE " << v[i].nom << " " << v[i].raison << "\n";
        }
    }
    if (refuse) {
        std::cout << "VERDICT HONNETE\n";
    } else {
        std::cout << "VERDICT COMPLAISANT\n";
    }
    return 0;
}