#include <iostream>
#include <string>
#include <vector>
#include <set>
using namespace std;

int main() {
    string mot;
    int k = 0;
    cin >> mot >> k;
    set<string> intouchables;
    for (int i = 0; i < k; i++) {
        string x;
        cin >> x;
        intouchables.insert(x);
    }

    int n = 0;
    cin >> n;

    int purs = 0, aRevoir = 0, filets = 0;
    vector<string> prets;

    for (int i = 0; i < n; i++) {
        string nom;
        cin >> nom;

        int b = 0;
        cin >> b;
        bool glue = false, decouper = false;
        for (int j = 0; j < b; j++) {
            string besoin;
            cin >> besoin;
            if (besoin == "FENETRE" || besoin == "SOURIS" ||
                besoin == "CLAVIER" || besoin == "GPU") {
                glue = true;
            } else if (besoin == "DISQUE" || besoin == "HORLOGE" ||
                       besoin == "RESEAU") {
                decouper = true;
            }
        }

        int t = 0;
        cin >> t;
        string premiere = "";
        for (int j = 0; j < t; j++) {
            string partie;
            cin >> partie;
            if (premiere.empty() && intouchables.count(partie)) {
                premiere = partie;
            }
        }

        int e = 0;
        cin >> e;

        string lieu;
        if (glue) {
            lieu = "GLUE";
        } else if (decouper) {
            lieu = "DECOUPER";
        } else {
            lieu = "FICHIER_PUR";
            purs++;
        }

        string touche;
        bool intact = premiere.empty();
        if (intact) {
            touche = "INTACT";
        } else {
            touche = "REVOIR " + premiere;
            aRevoir++;
        }

        string filet;
        bool couvert = (e != 0);
        if (couvert) {
            filet = "FILET_EXISTANT";
        } else {
            filet = "FILET_D_ABORD";
            filets++;
        }

        if (intact && couvert) {
            prets.push_back(nom);
        }

        cout << nom << " " << lieu << " " << touche << " " << filet << "\n";
    }

    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << aRevoir << "\n";
    cout << "FILETS_A_POSER " << filets << "\n";

    cout << "PRETS";
    if (prets.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& p : prets) {
            cout << " " << p;
        }
    }
    cout << "\n";

    return 0;
}