#include <iostream>
#include <string>

int main() {
    // Ligne 1 : FENETRE W H
    std::string mot;
    long long W, H;
    std::cin >> mot >> W >> H;

    // Ligne 2 : VUE cx cy ZOOM z
    long long cx, cy, z;
    std::string motZoom;
    std::cin >> mot >> cx >> cy >> motZoom >> z;

    int n;
    std::cin >> n;

    int repares = 0, casses = 0, intacts = 0;

    for (int i = 0; i < n; i++) {
        std::string nom, genre;
        long long x, y;
        std::cin >> nom >> genre >> x >> y;

        // Projection P : monde vers pixel.
        long long px = (x - cx) * z + W / 2;
        long long py = (y - cy) * z + H / 2;

        // Ce qu'on donne au moteur, et le pixel voulu.
        long long gx, gy, vx, vy;
        if (genre == "MONDE") {
            gx = x;  gy = y;
            vx = px; vy = py;
        } else if (genre == "MAIN") {
            gx = px; gy = py;
            vx = px; vy = py;
        } else { // ECRAN
            gx = x;  gy = y;
            vx = x;  vy = y;
        }

        // Avant : le moteur dessine ce qu'on lui donne.
        long long ax = gx, ay = gy;

        // Après : le moteur applique P à ce qu'on lui donne.
        long long bx = (gx - cx) * z + W / 2;
        long long by = (gy - cy) * z + H / 2;

        bool justeAvant = (ax == vx && ay == vy);
        bool justeApres = (bx == vx && by == vy);

        std::string statut;
        if (justeAvant && justeApres) {
            statut = "INTACT";
            intacts++;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            repares++;
        } else if (justeAvant && !justeApres) {
            statut = "CASSE";
            casses++;
        } else {
            // Faux avant et faux après : le sujet ne le nomme pas.
            // On ne compte rien (voir remarque plus bas).
            statut = "";
        }

        std::cout << nom << " AVANT " << ax << " " << ay
                  << " APRES " << bx << " " << by;
        if (!statut.empty()) std::cout << " " << statut;
        std::cout << "\n";
    }

    std::cout << "REPARES " << repares << "\n";
    std::cout << "CASSES " << casses << "\n";
    std::cout << "INTACTS " << intacts << "\n";
    return 0;
}