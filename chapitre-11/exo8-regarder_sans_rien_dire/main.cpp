#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Contournement {
    std::string nom;
    int fois;
    int premier;
    int ordre;
};

int main() {
    std::string mot;
    int n = 0;
    std::cin >> mot >> n;

    std::vector<Contournement> liste;
    std::map<std::string, int> index;
    int horsSeance = 0;

    for (int i = 0; i < n; i++) {
        std::string hms;
        std::string nom;
        std::cin >> hms >> nom;
        int minutes = std::stoi(hms.substr(0, 2));
        int secondes = std::stoi(hms.substr(3, 2));
        int t = minutes * 60 + secondes;
        if (t > 1200) {
            horsSeance++;
            continue;
        }
        auto it = index.find(nom);
        if (it == index.end()) {
            Contournement c;
            c.nom = nom;
            c.fois = 1;
            c.premier = t;
            c.ordre = (int)liste.size();
            index[nom] = (int)liste.size();
            liste.push_back(c);
        } else {
            Contournement& c = liste[it->second];
            c.fois++;
            if (t < c.premier) {
                c.premier = t;
            }
        }
    }

    int m = 0;
    std::cin >> mot >> m;
    std::vector<std::string> cites;
    std::set<std::string> ensembleCites;
    for (int i = 0; i < m; i++) {
        std::string nom;
        std::cin >> nom;
        cites.push_back(nom);
        ensembleCites.insert(nom);
    }

    std::vector<Contournement> tri = liste;
    std::sort(tri.begin(), tri.end(),
              [](const Contournement& a, const Contournement& b) {
                  if (a.fois != b.fois) {
                      return a.fois > b.fois;
                  }
                  if (a.premier != b.premier) {
                      return a.premier < b.premier;
                  }
                  return a.ordre < b.ordre;
              });

    int nonDits = 0;
    long long sommeNonDits = 0;
    long long sommeTous = 0;

    for (const Contournement& c : tri) {
        bool dit = ensembleCites.count(c.nom) > 0;
        std::cout << c.nom << " " << c.fois << (dit ? " DIT" : " NON_DIT") << "\n";
        sommeTous += c.fois;
        if (!dit) {
            nonDits++;
            sommeNonDits += c.fois;
        }
    }

    long long part = 0;
    if (sommeTous > 0) {
        part = (100 * sommeNonDits) / sommeTous;
    }

    std::cout << "NON_DITS " << nonDits << "\n";
    std::cout << "PART_NON_DITE " << part << "\n";

    std::cout << "DIT_SANS_VU";
    bool aucun = true;
    for (const std::string& nom : cites) {
        if (index.find(nom) == index.end()) {
            std::cout << " " << nom;
            aucun = false;
        }
    }
    if (aucun) {
        std::cout << " AUCUN";
    }
    std::cout << "\n";

    std::cout << "HORS_SEANCE " << horsSeance << "\n";
    return 0;
}