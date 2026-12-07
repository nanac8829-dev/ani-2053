#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;

    int descendre = 0, contourner = 0, chercher = 0, honnetes = 0;

    for (int i = 0; i < n; i++) {
        std::string nom, mot;
        std::string dr, te, g, co, rv, rt;
        int c, l, f;

        // nom DROIT dr TEMOIN te GENRE g CORRECTION c LIVRAISON l
        // FICHIERS f COMMENTAIRE co REVERSIBLE rv RETRAIT rt
        std::cin >> nom
                 >> mot >> dr
                 >> mot >> te
                 >> mot >> g
                 >> mot >> c
                 >> mot >> l
                 >> mot >> f
                 >> mot >> co
                 >> mot >> rv
                 >> mot >> rt;

        // Décision : première règle qui s'applique.
        std::string decision;
        if (dr == "NON") {
            decision = "CONTOURNER";
        } else if (te == "NON") {
            decision = "CHERCHER";
        } else if (c > l) {
            decision = "CONTOURNER_ET_TICKET";
        } else {
            decision = "DESCENDRE";
        }

        bool contourne = (decision == "CONTOURNER" ||
                          decision == "CONTOURNER_ET_TICKET");

        std::string qualite;
        if (contourne) {
            if (co == "NON") {
                qualite = "SILENCIEUX";
            } else if (f > 1 || rv == "NON") {
                qualite = "DEUXIEME_COUCHE";
            } else if (rt == "NON") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
            }
        }

        std::cout << nom << " " << decision;
        if (contourne) std::cout << " " << qualite;
        if (g == "CONCEPTION" && decision != "CHERCHER") std::cout << " ANNONCER";
        std::cout << "\n";

        if (decision == "DESCENDRE") descendre++;
        else if (decision == "CHERCHER") chercher++;
        else {
            contourner++;
            if (qualite == "HONNETE") honnetes++;
        }
    }

    std::cout << "DESCENDRE " << descendre << "\n";
    std::cout << "CONTOURNER " << contourner << "\n";
    std::cout << "CHERCHER " << chercher << "\n";
    std::cout << "HONNETES " << honnetes << "\n";
    return 0;
}