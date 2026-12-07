#include <iostream>
#include <string>
#include <vector>
#include <set>

int main() {
    // Ligne 1 : DEFAUT r l1 ... lr
    std::string mot;
    int r;
    std::cin >> mot >> r;
    std::vector<int> defaut(r);
    for (int i = 0; i < r; i++) std::cin >> defaut[i];

    int n;
    std::cin >> n;

    std::vector<std::string> auteur(n + 1), texte(n + 1);
    std::vector<std::vector<int>> deps(n + 1);

    for (int i = 0; i < n; i++) {
        int k, d;
        std::string a;
        std::cin >> k >> a >> d;
        auteur[k] = a;
        for (int j = 0; j < d; j++) {
            int x;
            std::cin >> x;
            deps[k].push_back(x);
        }
        // Le reste de la ligne : le texte, espaces compris.
        std::string reste;
        std::getline(std::cin, reste);
        if (!reste.empty() && reste.back() == '\r') reste.pop_back();
        if (!reste.empty() && reste[0] == ' ') reste.erase(0, 1);
        texte[k] = reste;
    }

    std::vector<bool> gardee(n + 1, true);
    int essais = 0, refus = 0;
    std::set<int> decisives;

    for (int k = n; k >= 1; k--) {
        essais++;
        gardee[k] = false;

        // 1) Compilation : une ligne gardée dépend-elle d'une ligne enlevée ?
        bool compile = true;
        for (int j = 1; j <= n && compile; j++) {
            if (!gardee[j]) continue;
            for (int d : deps[j]) {
                if (!gardee[d]) { compile = false; break; }
            }
        }

        if (!compile) {
            gardee[k] = true;
            refus++;
            continue;
        }

        // 2) Défaut : toutes les lignes du défaut sont-elles encore là ?
        bool defautPresent = true;
        for (int l : defaut) {
            if (!gardee[l]) { defautPresent = false; break; }
        }

        if (!defautPresent) {
            gardee[k] = true;
            decisives.insert(k);
        }
        // sinon k reste enlevée
    }

    int g = 0;
    for (int k = 1; k <= n; k++) {
        if (gardee[k]) {
            std::cout << k << " " << texte[k] << "\n";
            g++;
        }
    }

    std::cout << "LIGNES " << g << "\n";
    std::cout << "ESSAIS " << essais << "\n";
    std::cout << "REFUS " << refus << "\n";

    std::cout << "DECISIVES";
    for (int k : decisives) std::cout << " " << k;
    std::cout << "\n";

    int premiereApp = -1;
    for (int k : decisives) {          // set : ordre croissant
        if (auteur[k] == "APP") { premiereApp = k; break; }
    }
    if (premiereApp >= 0)
        std::cout << "VERDICT REGARDEZ_LIGNE " << premiereApp << "\n";
    else
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";

    return 0;
}