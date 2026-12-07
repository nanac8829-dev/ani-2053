#include <iostream>
#include <string>
#include <vector>

int main() {
    // Première ligne : le mot COUTS, puis les quatre coûts.
    std::string mot;
    int c[4];
    std::cin >> mot >> c[0] >> c[1] >> c[2] >> c[3];

    int n;
    std::cin >> n;

    int chezVous = 0, enDessous = 0, total = 0;
    std::vector<std::string> longs;  // défauts de plus d'une heure

    for (int i = 0; i < n; i++) {
        std::string nom, motA, a, motL, l, motE, e, motT, t;
        // On lit les quatre réponses, même celles qui ne servent pas.
        std::cin >> nom >> motA >> a >> motL >> l >> motE >> e >> motT >> t;

        int q = 0;
        bool dessous = false;

        if (a == "NON") {
            q = 1;
            dessous = false;
        } else if (l == "NON") {
            q = 2;
            dessous = true;
        } else if (e == "ECHOUE") {
            q = 3;
            dessous = true;
        } else {
            q = 4;
            dessous = (t == "REPRODUIT");
        }

        // Minutes : somme des coûts des q premières questions.
        int m = 0;
        for (int k = 0; k < q; k++) m += c[k];

        std::cout << nom << " " << (dessous ? "EN_DESSOUS" : "CHEZ_VOUS")
                  << " " << q << " " << m << "\n";

        if (dessous) enDessous++;
        else chezVous++;
        total += m;
        if (m > 60) longs.push_back(nom);
    }

    std::cout << "CHEZ_VOUS " << chezVous << "\n";
    std::cout << "EN_DESSOUS " << enDessous << "\n";
    std::cout << "MINUTES " << total << "\n";

    std::cout << "PLUS_D_UNE_HEURE";
    if (longs.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : longs) std::cout << " " << nom;
    }
    std::cout << "\n";

    return 0;
}