#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        std::string mot;
        std::string dr;
        std::string te;
        std::string genre;
        std::string co;
        std::string rv;
        std::string rt;
        int c = 0;
        int l = 0;
        int f = 0;

        if (!(std::cin >> nom >> mot >> dr >> mot >> te >> mot >> genre
                       >> mot >> c >> mot >> l >> mot >> f
                       >> mot >> co >> mot >> rv >> mot >> rt)) {
            break;
        }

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

        bool contourne = (decision == "CONTOURNER"
                          || decision == "CONTOURNER_ET_TICKET");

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
        if (contourne) {
            std::cout << " " << qualite;
        }
        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            std::cout << " ANNONCER";
        }
        std::cout << "\n";

        if (decision == "DESCENDRE") {
            descendre++;
        } else if (decision == "CHERCHER") {
            chercher++;
        } else {
            contourner++;
            if (qualite == "HONNETE") {
                honnetes++;
            }
        }
    }

    std::cout << "DESCENDRE " << descendre << "\n";
    std::cout << "CONTOURNER " << contourner << "\n";
    std::cout << "CHERCHER " << chercher << "\n";
    std::cout << "HONNETES " << honnetes << "\n";
    return 0;
}