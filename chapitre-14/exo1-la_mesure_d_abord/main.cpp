#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    int fichiers = 0;
    int regles = 0;
    int glue = 0;
    vector<string> dossiers;

    for (int i = 0; i < n; i++) {
        string chemin;
        int lignes;
        string genre;
        cin >> chemin >> lignes >> genre;

        // on ignore les fichiers de projet
        if (genre == "PROJET") {
            continue;
        }

        fichiers++;
        if (genre == "REGLES") {
            regles = regles + lignes;
        }
        if (genre == "GLUE") {
            glue = glue + lignes;
        }

        // on cherche la position du dernier /
        int pos = -1;
        for (int j = 0; j < chemin.size(); j++) {
            if (chemin[j] == '/') {
                pos = j;
            }
        }

        string dossier;
        if (pos == -1) {
            dossier = ".";
        } else {
            dossier = chemin.substr(0, pos);
        }

        // on regarde si on connait deja ce dossier
        bool dejaVu = false;
        for (int j = 0; j < dossiers.size(); j++) {
            if (dossiers[j] == dossier) {
                dejaVu = true;
            }
        }
        if (dejaVu == false) {
            dossiers.push_back(dossier);
        }
    }

    int lignesTotal = regles + glue;

    // le rapport
    string rapport;
    if (regles == 0 && glue == 0) {
        rapport = "AUCUN";
    } else if (regles == 0) {
        rapport = "SANS_REGLES";
    } else if (glue == 0) {
        rapport = "SANS_GLUE";
    } else if (glue >= regles) {
        // arrondi au plus proche, la moitie vers le haut
        int k = (2 * glue + regles) / (2 * regles);
        rapport = "1:" + to_string(k);
    } else {
        int k = (2 * regles + glue) / (2 * glue);
        rapport = to_string(k) + ":1";
    }

    // la lecture
    string lecture;
    if (fichiers == 0) {
        lecture = "AUCUNE";
    } else if (dossiers.size() >= 2) {
        lecture = "PAR_DOSSIERS";
    } else {
        lecture = "BOUT_EN_BOUT";
    }

    cout << "FICHIERS " << fichiers << endl;
    cout << "LIGNES " << lignesTotal << endl;
    cout << "REGLES " << regles << endl;
    cout << "GLUE " << glue << endl;
    cout << "RAPPORT " << rapport << endl;
    cout << "DOSSIERS " << dossiers.size() << endl;
    cout << "LECTURE " << lecture << endl;

    return 0;
}