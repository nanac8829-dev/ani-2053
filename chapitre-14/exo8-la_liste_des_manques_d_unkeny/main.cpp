#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;

    vector<string> maintenant;
    vector<string> decouper;
    vector<string> enPassant;
    vector<string> jamais;

    int offerts = 0;
    int dettes = 0;
    int ecartes = 0;

    for (int i = 0; i < n; i++) {
        string genre;
        cin >> genre;

        if (genre == "QUESTION") {
            string nom;
            string reponse;
            string valeur;
            string cout_;
            cin >> nom >> reponse >> valeur >> cout_;

            if (reponse == "OUI") {
                offerts++;
            } else {
                if (valeur == "FORTE" && cout_ == "FAIBLE") {
                    maintenant.push_back(nom);
                } else if (valeur == "FORTE" && cout_ == "ELEVE") {
                    decouper.push_back(nom);
                } else if (valeur == "FAIBLE" && cout_ == "FAIBLE") {
                    enPassant.push_back(nom);
                } else {
                    jamais.push_back(nom);
                }
            }
        } else {
            string nom;
            cin >> nom;
            if (genre == "DETTE") {
                dettes++;
            } else {
                ecartes++;
            }
        }
    }

    int manques = maintenant.size() + decouper.size() + enPassant.size() + jamais.size();

    for (int i = 0; i < maintenant.size(); i++) {
        cout << maintenant[i] << " MAINTENANT" << endl;
    }
    for (int i = 0; i < decouper.size(); i++) {
        cout << decouper[i] << " DECOUPER" << endl;
    }
    for (int i = 0; i < enPassant.size(); i++) {
        cout << enPassant[i] << " EN_PASSANT" << endl;
    }
    for (int i = 0; i < jamais.size(); i++) {
        cout << jamais[i] << " JAMAIS" << endl;
    }

    string liste;
    if (manques == 0) {
        liste = "VIDE";
    } else if (manques >= 3 && jamais.size() == 0) {
        liste = "SANS_REFUS";
    } else {
        liste = "DECIDEE";
    }

    cout << "OFFERTS " << offerts << endl;
    cout << "MANQUES " << manques << endl;
    cout << "DETTES " << dettes << endl;
    cout << "ECARTES " << ecartes << endl;
    cout << "LISTE " << liste << endl;

    return 0;
}