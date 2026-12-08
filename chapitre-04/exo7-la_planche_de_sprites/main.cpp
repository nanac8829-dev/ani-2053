#include <iostream>

int main() {
    long long C = 0;
    long long R = 0;
    long long W = 0;
    long long H = 0;
    long long F = 1;
    long long D = 1;
    long long P = 1;
    std::cin >> C >> R >> W >> H >> F >> D >> P;

    int n = 0;
    std::cin >> n;

    long long acc = 0;
    long long cur = 0;
    int avances = 0;
    int plafonnes = 0;

    for (int i = 0; i < n; i++) {
        long long dt = 0;
        if (!(std::cin >> dt)) {
            break;
        }
        if (dt > P) {
            dt = P;
            plafonnes++;
        }
        acc += dt;
        while (acc >= D) {
            acc -= D;
            cur = (cur + 1) % F;
            avances++;
        }
        long long x = (cur % C) * W;
        long long y = (cur / C) * H;
        std::cout << cur << " " << x << " " << y << " " << W << " " << H << "\n";
    }

    std::cout << "AVANCES " << avances << "\n";
    std::cout << "PLAFONNES " << plafonnes << "\n";
    return 0;
}