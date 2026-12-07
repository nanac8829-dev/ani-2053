#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::string mot;
    int r = 0;
    std::cin >> mot >> r;

    std::vector<int> defaut(r);
    for (int i = 0; i < r; i++) {
        std::cin >> defaut[i];
    }

    int n = 0;
    std::cin >> n;

    std::vector<std::string> auteur(n + 1);
    std::vector<std::string> texte(n + 1);
    std::vector<std::vector<int>> deps(n + 1);

    for (int i = 0; i < n; i++) {
        int k = 0;
        int d = 0;
        std::string a;
        std::cin >> k >> a >> d;
        auteur[k] = a;
        for (int j = 0; j < d; j++) {
            int x = 0;
            std::cin >> x;
            deps[k].push_back(x);
        }
        std::string reste;
        std::getline(std::cin, reste);
        if (!reste.empty() && reste.back() == '\r') {
            reste.pop_back();
        }
        if (!reste.empty() && reste[0] == ' ') {
            reste.erase(0, 1);
        }
        texte[k] = reste;
    }

    std::vector<bool> gardee(n + 1, true);
    int essais = 0;
    int refus = 0;
    std::set<int> decisives;

    for (int k = n; k >= 1; k--) {
        essais++;
        gardee[k] = false;

        bool compile = true;
        for (int j = 1; j <= n && compile; j++) {
            if (!gardee[j]) {
                continue;
            }
            for (int d : deps[j]) {
                if (!gardee[d]) {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile) {
            gardee[k] = true;
            refus++;
            continue;
        }

        bool defautPresent = true;
        for (int l : defaut) {
            if (!gardee[l]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardee[k] = true;
            decisives.insert(k);
        }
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
    for (int k : decisives) {
        std::cout << " " << k;
    }
    std::cout << "\n";

    int premiereApp = -1;
    for (int k : decisives) {
        if (auteur[k] == "APP") {
            premiereApp = k;
            break;
        }
    }
    if (premiereApp >= 0) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << premiereApp << "\n";
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}