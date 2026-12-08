#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Evt {
    long long tour;
    int ordre;
    int seq;
    std::string texte;
};

std::vector<std::string> couper(const std::string& s, char sep) {
    std::vector<std::string> r;
    std::string cur;
    for (char c : s) {
        if (c == sep) {
            r.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    r.push_back(cur);
    return r;
}

bool entier(const std::string& s, long long& v) {
    size_t i = 0;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) {
        i++;
    }
    if (i >= s.size() || s.size() - i > 18) {
        return false;
    }
    for (size_t j = i; j < s.size(); j++) {
        if (s[j] < '0' || s[j] > '9') {
            return false;
        }
    }
    v = std::stoll(s);
    return true;
}

int main() {
    long long exitN = 0;
    bool aExit = false;
    int ignores = 0;
    int seq = 0;
    std::vector<Evt> actions;
    std::vector<long long> captures;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        size_t eq = ligne.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string nom = ligne.substr(0, eq);
        std::string val = ligne.substr(eq + 1);
        long long n = 0;

        if (nom == "NK_AGENT_SHOT") {
            std::vector<std::string> el = couper(val, ',');
            int gardes = 0;
            for (const std::string& e : el) {
                if (gardes >= 8) {
                    ignores++;
                } else if (entier(e, n)) {
                    captures.push_back(n);
                    gardes++;
                } else {
                    ignores++;
                }
            }
        } else if (nom == "NK_AGENT_EXIT") {
            if (entier(val, n)) {
                exitN = n;
                aExit = true;
            } else {
                ignores++;
            }
        } else if (nom == "NK_AGENT_PACK") {
            if (entier(val, n)) {
                actions.push_back({n, 5, seq++, "RANGE"});
            } else {
                ignores++;
            }
        } else if (nom == "NK_AGENT_PAN" || nom == "NK_AGENT_MOVE") {
            std::vector<std::string> f = couper(val, ':');
            if (f.size() >= 3 && entier(f[0], n)) {
                bool pan = (nom == "NK_AGENT_PAN");
                std::string t = pan ? "PAN " : "MOVE ";
                t += f[1] + " " + f[2];
                actions.push_back({n, pan ? 0 : 4, seq++, t});
            } else {
                ignores++;
            }
        } else if (nom == "NK_AGENT_ZOOM") {
            std::vector<std::string> f = couper(val, ':');
            if (f.size() >= 4 && entier(f[0], n)) {
                actions.push_back({n, 1, seq++,
                                   "ZOOM " + f[1] + " " + f[2] + " " + f[3]});
            } else {
                ignores++;
            }
        } else if (nom == "NK_AGENT_GRID") {
            std::vector<std::string> f = couper(val, ':');
            if (f.size() >= 2 && entier(f[0], n)) {
                actions.push_back({n, 6, seq++, "GRILLE " + f[1]});
            } else {
                ignores++;
            }
        } else if (nom == "NK_AGENT_CLICK") {
            std::vector<std::string> el = couper(val, ';');
            int gardes = 0;
            for (const std::string& e : el) {
                std::vector<std::string> f = couper(e, ':');
                if (gardes >= 8) {
                    ignores++;
                } else if (f.size() >= 3 && entier(f[0], n)) {
                    actions.push_back({n, 3, seq++,
                                       "CLIC " + f[1] + " " + f[2]});
                    gardes++;
                } else {
                    ignores++;
                }
            }
        } else if (nom == "NK_AGENT_DROP") {
            std::vector<std::string> el = couper(val, ';');
            int gardes = 0;
            for (const std::string& e : el) {
                size_t c1 = e.find(':');
                size_t c2 = (c1 == std::string::npos) ? c1 : e.find(':', c1 + 1);
                size_t c3 = (c2 == std::string::npos) ? c2 : e.find(':', c2 + 1);
                if (gardes >= 8) {
                    ignores++;
                } else if (c3 != std::string::npos && entier(e.substr(0, c1), n)) {
                    std::string px = e.substr(c1 + 1, c2 - c1 - 1);
                    std::string py = e.substr(c2 + 1, c3 - c2 - 1);
                    std::string chemin = e.substr(c3 + 1);
                    actions.push_back({n, 2, seq++,
                                       "DEPOT " + chemin + " " + px + " " + py});
                    gardes++;
                } else {
                    ignores++;
                }
            }
        }
    }

    bool stop = aExit && exitN > 0;
    int jamais = 0;
    std::vector<Evt> jeu;

    for (const Evt& a : actions) {
        bool a_lieu = (a.tour > 0) && (!stop || a.tour < exitN);
        if (a_lieu) {
            jeu.push_back(a);
        } else {
            jamais++;
        }
    }
    for (long long c : captures) {
        bool a_lieu = (c >= 1) && (!stop || c <= exitN);
        if (a_lieu) {
            jeu.push_back({c - 1, 7, seq++, "CAPTURE"});
        } else {
            jamais++;
        }
    }

    std::stable_sort(jeu.begin(), jeu.end(), [](const Evt& x, const Evt& y) {
        if (x.tour != y.tour) {
            return x.tour < y.tour;
        }
        if (x.ordre != y.ordre) {
            return x.ordre < y.ordre;
        }
        return x.seq < y.seq;
    });

    for (const Evt& e : jeu) {
        std::cout << "TOUR " << e.tour << " " << e.texte << "\n";
    }
    if (stop) {
        std::cout << "ARRET " << (exitN - 1) << "\n";
    } else {
        std::cout << "SANS_ARRET\n";
    }
    std::cout << "JAMAIS " << jamais << "\n";
    std::cout << "IGNORES " << ignores << "\n";
    return 0;
}