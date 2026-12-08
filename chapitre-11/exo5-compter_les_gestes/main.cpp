#include <iostream>
#include <string>

void ecrire(long long s) {
    long long m = s / 60;
    long long r = s % 60;
    std::cout << m << ":";
    if (r < 10) {
        std::cout << "0";
    }
    std::cout << r;
}

int main() {
    bool actif = false;
    std::string nom;
    long long minG = 0;
    long long parjour = 0;
    long long debut = 0;
    long long gestes = 0;
    long long attente = 0;
    long long total = 0;

    long long t = 0;
    std::string cmd;
    while (std::cin >> t >> cmd) {
        if (cmd == "DEBUT") {
            std::cin >> nom >> minG >> parjour;
            actif = true;
            debut = t;
            gestes = 0;
            attente = 0;
        } else if (cmd == "FIN") {
            std::string autre;
            std::cin >> autre;
            if (actif) {
                long long en_trop = 0;
                if (gestes > minG) {
                    en_trop = gestes - minG;
                }
                long long secondes = (attente * parjour) / 1000;
                total += secondes;
                std::cout << nom << " GESTES " << gestes
                          << " EN_TROP " << en_trop
                          << " DUREE " << (t - debut)
                          << " ATTENTE " << attente << " JOUR ";
                ecrire(secondes);
                std::cout << "\n";
                actif = false;
            }
        } else if (cmd == "TOUCHE") {
            std::string x;
            std::cin >> x;
            if (actif) {
                gestes++;
            }
        } else if (cmd == "ATTENTE") {
            long long d = 0;
            std::cin >> d;
            if (actif) {
                attente += d;
            }
        } else {
            if (actif) {
                gestes++;
            }
        }
    }

    if (actif) {
        std::cout << nom << " INACHEVEE\n";
    }
    std::cout << "TOTAL_JOUR ";
    ecrire(total);
    std::cout << "\n";
    return 0;
}