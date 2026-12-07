#include <algorithm>
#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    int refuses = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        int w = 0;
        int h = 0;
        int px = 0;
        int py = 0;
        int ox = 0;
        int oy = 0;
        int sx = 0;
        int sy = 0;
        int angle = 0;
        std::cin >> nom >> w >> h >> px >> py >> ox >> oy >> sx >> sy >> angle;

        if (angle % 90 != 0) {
            std::cout << nom << " ANGLE REFUSE\n";
            refuses++;
            continue;
        }

        int a = ((angle % 360) + 360) % 360;
        int c = 0;
        int s = 0;
        if (a == 0) {
            c = 1;
            s = 0;
        } else if (a == 90) {
            c = 0;
            s = 1;
        } else if (a == 180) {
            c = -1;
            s = 0;
        } else {
            c = 0;
            s = -1;
        }

        int lx[4] = {0, w, w, 0};
        int ly[4] = {0, 0, h, h};
        int mx[4];
        int my[4];

        for (int k = 0; k < 4; k++) {
            int ax = (lx[k] - ox) * sx;
            int ay = (ly[k] - oy) * sy;
            int rx = ax * c - ay * s;
            int ry = ax * s + ay * c;
            mx[k] = px + rx;
            my[k] = py + ry;
        }

        std::cout << nom << " COINS";
        for (int k = 0; k < 4; k++) {
            std::cout << " " << mx[k];
            std::cout << " " << my[k];
        }
        std::cout << "\n";

        int minx = *std::min_element(mx, mx + 4);
        int maxx = *std::max_element(mx, mx + 4);
        int miny = *std::min_element(my, my + 4);
        int maxy = *std::max_element(my, my + 4);

        std::cout << nom << " BOITE";
        std::cout << " " << minx;
        std::cout << " " << miny;
        std::cout << " " << maxx;
        std::cout << " " << maxy;
        std::cout << "\n";
    }

    std::cout << "REFUSES " << refuses << "\n";
    return 0;
}