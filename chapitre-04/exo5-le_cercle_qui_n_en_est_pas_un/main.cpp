#include <iostream>
#include <cmath>

int main() {
    const double PI = 3.141592653589793;

    int n;
    std::cin >> n;

    int visibles = 0;
    int refuses = 0;

    for (int i = 0; i < n; i++) {
        long long r, seg;
        std::cin >> r >> seg;

        // Moins de 3 segments : ce n'est pas un cercle.
        if (seg < 3) {
            std::cout << r << " " << seg << " REFUSE\n";
            refuses++;
            continue;
        }

        // Écart entre le vrai cercle et le polygone, en pixels.
        double g = (double)r * (1.0 - std::cos(PI / (double)seg));

        // Écart en millièmes de pixel, arrondi vers le bas.
        long long ecart = (long long)std::floor(g * 1000.0);

        // Rayon nul : g vaut zéro, aucun zoom ne montre les segments.
        if (g == 0.0) {
            std::cout << r << " " << seg << " " << ecart << " JAMAIS\n";
            continue;
        }

        // Zoom en pour cent, arrondi vers le haut.
        long long zoom = (long long)std::ceil(100.0 / g);

        if (zoom <= 100) {
            std::cout << r << " " << seg << " " << ecart << " " << zoom << " VISIBLE\n";
            visibles++;
        } else {
            std::cout << r << " " << seg << " " << ecart << " " << zoom << " INVISIBLE\n";
        }
    }

    std::cout << "VISIBLES " << visibles << "\n";
    std::cout << "REFUSES " << refuses << "\n";
    return 0;
}