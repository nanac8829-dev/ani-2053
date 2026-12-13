#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;

    // pour chaque etiquette : son nom, son nombre de commentaires,
    // et la liste des applications qui la documentent
    vector<string> etiquettes;
    vector<int> nbCommentaires;
    vector< vector<string> > applis;

    for (int i = 0; i < n; i++) {
        string application;
        string lieu;
        string etiquette;
        cin >> application >> lieu >> etiquette;

        // on cherche l'etiquette
        int trouve = -1;
        for (int j = 0; j < etiquettes.size(); j++) {
            if (etiquettes[j] == etiquette) {
                trouve = j;
            }
        }
        if (trouve == -1) {
            etiquettes.push_back(etiquette);
            nbCommentaires.push_back(0);
            vector<string> vide;
            applis.push_back(vide);
            trouve = etiquettes.size() - 1;
        }

        nbCommentaires[trouve]++;

        // on regarde si l'application est deja connue pour ce piege
        bool dejaVue = false;
        for (int j = 0; j < applis[trouve].size(); j++) {
            if (applis[trouve][j] == application) {
                dejaVue = true;
            }
        }
        if (dejaVue == false) {
            applis[trouve].push_back(application);
        }
    }

    // les corrections possibles
    int m = 0;
    cin >> m;
    vector<string> corrEtiquette;
    vector<string> corrEndroit;
    vector<int> corrAppelants;
    for (int i = 0; i < m; i++) {
        string etiquette;
        string endroit;
        int appelants;
        cin >> etiquette >> endroit >> appelants;
        corrEtiquette.push_back(etiquette);
        corrEndroit.push_back(endroit);
        corrAppelants.push_back(appelants);
    }

    int nbBibliotheque = 0;
    int nbLocaux = 0;
    long long commentairesEvites = 0;
    long long casseTotal = 0;

    for (int i = 0; i < etiquettes.size(); i++) {
        int k = applis[i].size();

        if (k < 2) {
            nbLocaux++;
            cout << etiquettes[i] << " LOCAL " << k << endl;
        } else {
            nbBibliotheque++;
            commentairesEvites = commentairesEvites + nbCommentaires[i];

            // on cherche la correction qui casse le moins d'appelants
            int meilleure = -1;
            for (int j = 0; j < corrEtiquette.size(); j++) {
                if (corrEtiquette[j] == etiquettes[i]) {
                    if (meilleure == -1 || corrAppelants[j] < corrAppelants[meilleure]) {
                        meilleure = j;
                    }
                }
            }

            cout << etiquettes[i] << " BIBLIOTHEQUE " << k << " CORRIGER ";
            if (meilleure == -1) {
                cout << "AUCUN" << endl;
            } else {
                cout << corrEndroit[meilleure] << " CASSE " << corrAppelants[meilleure] << endl;
                casseTotal = casseTotal + corrAppelants[meilleure];
            }
        }
    }

    cout << "BIBLIOTHEQUE " << nbBibliotheque << endl;
    cout << "LOCAUX " << nbLocaux << endl;
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << endl;
    cout << "CASSE_TOTAL " << casseTotal << endl;

    return 0;
}