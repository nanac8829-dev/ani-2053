#include <iostream>
#include <string>
#include <vector>

int n = 0;
std::vector<std::string> nom, etq, genre, cible, raison;
std::vector<int> val, cost, garde, eff, cas, rang;

bool avant(int a, int b) {
    if (cas[a] != cas[b]) {
        return cas[a] < cas[b];
    }
    if (rang[a] != rang[b]) {
        return rang[a] < rang[b];
    }
    if (eff[a] != eff[b]) {
        return eff[a] > eff[b];
    }
    if (cost[a] != cost[b]) {
        return cost[a] < cost[b];
    }
    return a < b;
}

int main() {
    std::cin >> n;
    nom.resize(n);
    etq.resize(n);
    genre.resize(n);
    cible.resize(n);
    raison.resize(n);
    val.resize(n);
    cost.resize(n);
    garde.assign(n, 1);
    eff.resize(n);
    cas.assign(n, 0);
    rang.assign(n, 0);

    for (int i = 0; i < n; i++) {
        std::cin >> nom[i] >> val[i] >> cost[i] >> etq[i] >> genre[i];
        if (genre[i] == "SOCLE") {
            std::cin >> cible[i];
        }
        eff[i] = val[i];
        if (genre[i] == "REECRITURE") {
            garde[i] = 0;
            raison[i] = "reecriture";
        } else if (genre[i] == "CHOIX") {
            garde[i] = 0;
            raison[i] = "choix";
        } else if (etq[i] == "-") {
            garde[i] = 0;
            raison[i] = "sans_etiquette";
        }
    }

    for (int i = 0; i < n; i++) {
        if (garde[i] == 1 && genre[i] == "SOCLE") {
            for (int j = 0; j < n; j++) {
                if (nom[j] == cible[i] && garde[j] == 1 && genre[j] == "MANQUE") {
                    if (val[j] > eff[i]) {
                        eff[i] = val[j];
                    }
                }
            }
        }
    }

    std::vector<int> ordre;
    for (int i = 0; i < n; i++) {
        if (garde[i] == 0) {
            continue;
        }
        bool forte = eff[i] >= 3;
        bool haut = cost[i] >= 3;
        if (forte && !haut) {
            cas[i] = 0;
        } else if (forte && haut) {
            cas[i] = 1;
        } else if (!forte && !haut) {
            cas[i] = 2;
        } else {
            cas[i] = 3;
        }
        if (etq[i] == "MESUREE") {
            rang[i] = 0;
        } else if (etq[i] == "OBSERVEE") {
            rang[i] = 1;
        } else {
            rang[i] = 2;
        }
        ordre.push_back(i);
    }

    for (size_t i = 1; i < ordre.size(); i++) {
        int x = ordre[i];
        size_t j = i;
        while (j > 0 && avant(x, ordre[j - 1])) {
            ordre[j] = ordre[j - 1];
            j--;
        }
        ordre[j] = x;
    }

    std::string cases[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "ON_NE_LE_FAIT_PAS"};
    bool refuse = false;
    for (size_t k = 0; k < ordre.size(); k++) {
        int i = ordre[k];
        std::cout << cases[cas[i]] << " " << nom[i] << " " << etq[i] << "\n";
        if (cas[i] == 3) {
            refuse = true;
        }
    }
    for (int i = 0; i < n; i++) {
        if (garde[i] == 0) {
            std::cout << "HORS_LISTE " << nom[i] << " " << raison[i] << "\n";
        }
    }
    if (refuse) {
        std::cout << "VERDICT HONNETE\n";
    } else {
        std::cout << "VERDICT COMPLAISANT\n";
    }
    return 0;
}