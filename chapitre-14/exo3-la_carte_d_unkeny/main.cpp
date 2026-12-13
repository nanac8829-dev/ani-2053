#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> noms;
    vector<int> comptes;
    int racine = 0;
    int fichiers = 0;

    string ligne;
    while (getline(cin, ligne)) {
        // on enleve le retour chariot si il y en a un
        if (ligne.size() > 0 && ligne[ligne.size() - 1] == '\r') {
            ligne = ligne.substr(0, ligne.size() - 1);
        }
        // on saute les lignes vides
        if (ligne.size() == 0) {
            continue;
        }

        fichiers++;

        // on cherche le premier /
        int pos = -1;
        for (int i = 0; i < ligne.size(); i++) {
            if (ligne[i] == '/') {
                pos = i;
                break;
            }
        }

        if (pos == -1) {
            racine++;
        } else {
            string dossier = ligne.substr(0, pos);

            // on regarde si le dossier existe deja
            int trouve = -1;
            for (int j = 0; j < noms.size(); j++) {
                if (noms[j] == dossier) {
                    trouve = j;
                }
            }
            if (trouve == -1) {
                noms.push_back(dossier);
                comptes.push_back(1);
            } else {
                comptes[trouve]++;
            }
        }
    }

    // tri des dossiers dans l'ordre ASCII (tri a bulles)
    for (int i = 0; i < noms.size(); i++) {
        for (int j = 0; j + 1 < noms.size() - i; j++) {
            if (noms[j] > noms[j + 1]) {
                string tmpNom = noms[j];
                noms[j] = noms[j + 1];
                noms[j + 1] = tmpNom;

                int tmpCompte = comptes[j];
                comptes[j] = comptes[j + 1];
                comptes[j + 1] = tmpCompte;
            }
        }
    }

    // le dossier le plus gros
    int indiceMax = -1;
    int maxi = 0;
    for (int i = 0; i < noms.size(); i++) {
        if (comptes[i] > maxi) {
            maxi = comptes[i];
            indiceMax = i;
        }
    }

    // le debordement
    string deborde = "AUCUN";
    if (noms.size() >= 2 && maxi >= 6) {
        bool ok = true;
        for (int i = 0; i < noms.size(); i++) {
            if (i != indiceMax) {
                if (maxi < 3 * comptes[i]) {
                    ok = false;
                }
            }
        }
        if (ok == true) {
            deborde = noms[indiceMax];
        }
    }

    for (int i = 0; i < noms.size(); i++) {
        cout << noms[i] << " " << comptes[i] << endl;
    }
    cout << "RACINE " << racine << endl;
    cout << "DOSSIERS " << noms.size() << endl;
    cout << "FICHIERS " << fichiers << endl;
    cout << "DEBORDE " << deborde << endl;

    return 0;
}