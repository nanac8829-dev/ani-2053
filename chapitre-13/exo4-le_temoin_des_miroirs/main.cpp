#include <iostream>
#include <string>

int main() {
    // Première ligne : MOTEUR suivi du mode.
    std::string mot, mode;
    std::cin >> mot >> mode;
    bool corrige = (mode == "AVEC_CORRECTION");

    int n;
    std::cin >> n;

    int echecs = 0, aveugles = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        int x, y, w, h, fx, fy;
        std::cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // Sans retournement : coin haut gauche (x, y), coin bas droit (x + w, y + h).
        int plainU0 = x, plainV0 = y, plainU1 = x + w, plainV1 = y + h;

        // Ce que le témoin attend : on échange dans le rectangle du sprite.
        int ex0 = plainU0, ey0 = plainV0, ex1 = plainU1, ey1 = plainV1;
        if (fx == 1) { ex0 = x + w; ex1 = x; }
        if (fy == 1) { ey0 = y + h; ey1 = y; }

        // Ce que le moteur donne.
        int u0, v0, u1, v1;
        if (corrige) {
            u0 = ex0; v0 = ey0; u1 = ex1; v1 = ey1;
        } else {
            u0 = plainU0; v0 = plainV0; u1 = plainU1; v1 = plainV1;
        }

        std::string verdict;
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        } else if (u0 == ex0 && v0 == ey0 && u1 == ex1 && v1 == ey1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            echecs++;
        }

        std::cout << nom << " " << u0 << " " << v0 << " "
                  << u1 << " " << v1 << " " << verdict << "\n";
    }

    std::cout << "ECHECS " << echecs << "\n";
    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << "\n";
    return 0;
}