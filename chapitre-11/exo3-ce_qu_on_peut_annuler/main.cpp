#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> pile;
    std::vector<int> traits;
    int numero = 0;
    int ops = 0;
    int annulables = 0;
    int k = 0;
    int justes = 0;
    int riens = 0;
    int trahis = 0;

    std::string mot;
    while (std::cin >> mot) {
        if (mot == "ANNULE") {
            k++;
            std::string x = "AUCUNE";
            if (!pile.empty()) {
                x = pile.back();
                pile.pop_back();
            }
            std::string y = "RIEN";
            if (!traits.empty()) {
                y = "TRAIT " + std::to_string(traits.back());
                traits.pop_back();
            }
            std::string verdict;
            if (y == x || (x == "AUCUNE" && y == "RIEN")) {
                verdict = "JUSTE";
                justes++;
            } else if (y == "RIEN") {
                verdict = "RIEN";
                riens++;
            } else {
                verdict = "TRAHI";
                trahis++;
            }
            std::cout << "ANNULE " << k << " ATTENDU " << x
                      << " OBTENU " << y << " " << verdict << "\n";
        } else {
            ops++;
            if (mot == "TRAIT") {
                numero++;
                annulables++;
                traits.push_back(numero);
                pile.push_back("TRAIT " + std::to_string(numero));
            } else if (mot == "EFFACE") {
                traits.clear();
                pile.push_back("EFFACE");
            } else if (mot == "RANGE") {
                pile.push_back("RANGE");
            } else {
                std::string nom;
                std::cin >> nom;
                pile.push_back(mot + " " + nom);
            }
        }
    }

    std::cout << "JUSTES " << justes << "\n";
    std::cout << "RIENS " << riens << "\n";
    std::cout << "TRAHIS " << trahis << "\n";
    std::cout << "ANNULABLES " << annulables << " SUR " << ops << "\n";
    return 0;
}