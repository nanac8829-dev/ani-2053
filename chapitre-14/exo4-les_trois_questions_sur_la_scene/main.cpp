#include <iostream>
#include <string>
#include <vector>
using namespace std;

// dit si le mot est deja dans la liste
bool estDans(vector<string> liste, string mot) {
    for (int i = 0; i < liste.size(); i++) {
        if (liste[i] == mot) {
            return true;
        }
    }
    return false;
}

// dit si le texte commence par le debut
bool commencePar(string texte, string debut) {
    if (texte.size() < debut.size()) {
        return false;
    }
    for (int i = 0; i < debut.size(); i++) {
        if (texte[i] != debut[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    vector<string> membres;
    vector<string> publiques;
    vector<string> appelants;
    long long corps = 0;

    string genre;
    while (cin >> genre) {
        if (genre == "MEMBRE") {
            string nom;
            cin >> nom;
            if (estDans(membres, nom) == false) {
                membres.push_back(nom);
            }
        } else if (genre == "METHODE") {
            string nom;
            string acces;
            cin >> nom >> acces;
            if (acces == "PUBLIQUE") {
                if (estDans(publiques, nom) == false) {
                    publiques.push_back(nom);
                }
            }
        } else if (genre == "CORPS") {
            string nom;
            long long lignes;
            cin >> nom >> lignes;
            corps = corps + lignes;
        } else if (genre == "APPEL") {
            string chemin;
            cin >> chemin;
            if (estDans(appelants, chemin) == false) {
                appelants.push_back(chemin);
            }
        }
    }

    // les applications des appelants
    bool moteur = false;
    vector<string> applications;
    for (int i = 0; i < appelants.size(); i++) {
        string chemin = appelants[i];
        if (commencePar(chemin, "Engine/") || commencePar(chemin, "Kernel/")) {
            moteur = true;
        } else if (commencePar(chemin, "Applications/")) {
            // le nom de l'application est entre le 1er et le 2eme /
            string reste = chemin.substr(13);
            string app = "";
            for (int j = 0; j < reste.size(); j++) {
                if (reste[j] == '/') {
                    break;
                }
                app = app + reste[j];
            }
            if (estDans(applications, app) == false) {
                applications.push_back(app);
            }
        }
    }

    string verdictAppelants;
    if (appelants.size() == 0) {
        verdictAppelants = "PERSONNE";
    } else if (moteur == true) {
        verdictAppelants = "MOTEUR";
    } else if (applications.size() == 1) {
        verdictAppelants = "UNE_APPLICATION " + applications[0];
    } else {
        verdictAppelants = "APPLICATIONS " + to_string(applications.size());
    }

    string verdict;
    if (membres.size() <= 3) {
        verdict = "SIMPLE";
    } else {
        verdict = "RICHE";
    }

    cout << "POSSEDE " << membres.size();
    for (int i = 0; i < membres.size(); i++) {
        cout << " " << membres[i];
    }
    cout << endl;

    cout << "APPELE_PAR " << verdictAppelants << endl;
    cout << "APPELANTS " << appelants.size() << endl;

    cout << "PROMET " << publiques.size();
    for (int i = 0; i < publiques.size(); i++) {
        cout << " " << publiques[i];
    }
    cout << endl;

    cout << "CORPS_EVITES " << corps << endl;
    cout << "VERDICT " << verdict << endl;

    return 0;
}