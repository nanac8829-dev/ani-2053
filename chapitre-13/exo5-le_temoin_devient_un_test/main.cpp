#include <iostream>
#include <string>
#include <vector>

int main() {
    // Première ligne : le mot TEXTURE, puis W et H.
    std::string mot;
    int W, H;
    std::cin >> mot >> W >> H;

    // Texture : H lignes de W entiers.
    std::vector<std::vector<long long>> tex(H, std::vector<long long>(W));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            std::cin >> tex[y][x];

    int k;
    std::cin >> k;

    int aveugles = 0, echecs = 0;

    for (int t = 0; t < k; t++) {
        std::string nom, flip;
        std::cin >> nom >> flip;

        // L'image obtenue est toujours lue, même si le test est aveugle.
        std::vector<std::vector<long long>> obtenue(H, std::vector<long long>(W));
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                std::cin >> obtenue[y][x];

        bool fx = (flip == "X" || flip == "XY");
        bool fy = (flip == "Y" || flip == "XY");

        // Image attendue : le pixel (x, y) montre le texel (x', y').
        std::vector<std::vector<long long>> attendue(H, std::vector<long long>(W));
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int xp = fx ? W - 1 - x : x;
                int yp = fy ? H - 1 - y : y;
                attendue[y][x] = tex[yp][xp];
            }
        }

        // Pixel qui distingue : premier pixel (ligne par ligne) dont
        // l'attendu diffère de la texture non retournée.
        int px = -1, py = -1;
        for (int y = 0; y < H && px < 0; y++) {
            for (int x = 0; x < W; x++) {
                if (attendue[y][x] != tex[y][x]) {
                    px = x;
                    py = y;
                    break;
                }
            }
        }

        if (px < 0) {
            std::cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;
        }

        // Nombre de pixels de l'image obtenue qui diffèrent de l'attendue.
        int d = 0;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                if (obtenue[y][x] != attendue[y][x]) d++;

        std::cout << nom << " PIXEL " << px << " " << py
                  << " ATTENDU " << attendue[py][px];
        if (d == 0) {
            std::cout << " OK\n";
        } else {
            std::cout << " ECHEC " << d << "\n";
            echecs++;
        }
    }

    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "ECHECS " << echecs << "\n";
    return 0;
}