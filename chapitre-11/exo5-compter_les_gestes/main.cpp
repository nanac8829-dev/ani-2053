#include <iostream>
#include <sstream>
#include <string>

std::string temps(long long s) {
    long long m = s / 60;
    long long r = s % 60;
    std::string res = std::to_string(m) + ":";
    if (r < 10) {
        res += "0";
    }
    res += std::to_string(r);
    return res;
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

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        long long t = 0;
        std::string cmd;
        if (!(flux >> t >> cmd)) {
            continue;
        }
        if (cmd == "DEBUT") {
            flux >> nom >> minG >> parjour;
            actif = true;
            debut = t;
            gestes = 0;
            attente = 0;
        } else if (cmd == "FIN") {
            if (actif) {
                long long enTrop = 0;
                if (gestes > minG) {
                    enTrop = gestes - minG;
                }
                long long secondes = (attente * parjour) / 1000;
                total += secondes;
                std::cout << nom << " GESTES " << gestes;
                std::cout << " EN_TROP " << enTrop;
                std::cout << " DUREE " << (t - debut);
                std::cout << " ATTENTE " << attente;
                std::cout << " JOUR " << temps(secondes) << "\n";
                actif = false;
            }
        } else if (cmd == "ATTENTE") {
            long long d = 0;
            flux >> d;
            if (actif) {
                attente += d;
            }
        } else if (cmd == "CLIC" || cmd == "TOUCHE" || cmd == "MOLETTE" || cmd == "GLISSE") {
            if (actif) {
                gestes++;
            }
        }
    }

    if (actif) {
        std::cout << nom << " INACHEVEE\n";
    }
    std::cout << "TOTAL_JOUR " << temps(total) << "\n";
    return 0;
}