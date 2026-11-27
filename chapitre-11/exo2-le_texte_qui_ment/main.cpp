#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>

int main() {
    int H;
    std::cin >> H;

    std::vector<std::string> hashes(H);
    std::map<std::string, int> index;
    std::vector<std::set<std::string>> etats(H);
    std::set<std::string> courant;

    for (int i = 0; i < H; ++i) {
        std::string action;
        int k;
        std::cin >> hashes[i] >> action >> k;
        index[hashes[i]] = i;
        for (int j = 0; j < k; ++j) {
            std::string f;
            std::cin >> f;
            if (action == "AJOUTE") {
                courant.insert(f);
            } else {
                courant.erase(f);
            }
        }
        etats[i] = courant;
    }

    int A = 0;
    std::cin >> A;

    int mensonges = 0;
    for (int a = 1; a <= A; ++a) {
        std::string h, etat, f;
        std::cin >> h >> etat >> f;
        int ecrit = index[h];
        bool aVenir = (etat == "A_VENIR");

        // vrai(i) : l'annonce est vraie au commit i
        auto vrai = [&](int i) {
            bool present = etats[i].count(f) > 0;
            return aVenir ? !present : present;
        };

        if (vrai(H - 1)) {
            std::cout << "ANNONCE " << a << " VRAI\n";
        } else {
            int i = H - 1;
            while (i - 1 >= ecrit && !vrai(i - 1)) {
                --i;
            }
            std::cout << "ANNONCE " << a << " MENT " << hashes[i] << "\n";
            ++mensonges;
        }
    }

    std::cout << "MENSONGES " << mensonges << "\n";
    return 0;
}