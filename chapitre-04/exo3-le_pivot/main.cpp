#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;

    int refuses = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        int w, h, px, py, ox, oy, sx, sy, angle;
        std::cin >> nom >> w >> h >> px >> py >> ox >> oy >> sx >> sy >> angle;

        // Un angle n'est accepté que s'il est multiple de 90.
        // angle % 90 vaut 0 aussi pour les négatifs (-90 % 90 == 0).
        if (angle % 90 != 0) {
            std::cout << nom << " ANGLE REFUSE\n";
            refuses++;
            continue;
        }

        // Ramener l'angle dans 0, 90, 180 ou 270.
        // En C++, -90 % 360 vaut -90 : on ajoute 360 puis on reprend le reste.
        int a = ((angle % 360) + 360) % 360;

        int c = 0, s = 0;
        if (a == 0)        { c = 1;  s = 0;  }
        else if (a == 90)  { c = 0;  s = 1;  }
        else if (a == 180) { c = -1; s = 0;  }
        else               { c = 0;  s = -1; } // 270

        // Coins locaux : haut-gauche, haut-droit, bas-droit, bas-gauche.
        int lx[4] = {0, w, w, 0};
        int ly[4] = {0, 0, h, h};

        int mx[4], my[4];
        for (int k = 0; k < 4; k++) {
            int ax = (lx[k] - ox) * sx;   // origine retirée, puis échelle
            int ay = (ly[k] - oy) * sy;
            int rx = ax * c - ay * s;     // rotation
            int ry = ax * s + ay * c;
            mx[k] = px + rx;              // ajout de la position
            my[k] = py + ry;
        }

        std::cout << nom