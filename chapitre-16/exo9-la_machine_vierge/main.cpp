#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// vrai si le nom est dans la liste
bool estDansLaListe(const vector<string>& liste, const string& nom)
{
    for (int i = 0; i < (int)liste.size(); i++)
    {
        if (liste[i] == nom)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    vector<string> besoinsNoms;      // le fichier de chaque BESOIN
    vector<string> besoinsMoments;   // le moment de chaque BESOIN
    vector<string> dossier;          // les fichiers du dossier (grandit pendant la simulation)
    vector<string> livres;           // les fichiers livres au depart (ne change pas)
    vector<string> seance;           // les actions de la seance

    string ligne;
    while (getline(cin, ligne))
    {
        // on enleve un eventuel retour chariot en fin de ligne
        if (!ligne.empty() && ligne[ligne.size() - 1] == '\r')
        {
            ligne.erase(ligne.size() - 1);
        }

        istringstream flux(ligne);
        string mot;
        flux >> mot;

        if (mot == "BESOIN")
        {
            string nom;
            string moment;
            flux >> nom >> moment;
            besoinsNoms.push_back(nom);
            besoinsMoments.push_back(moment);
        }
        else if (mot == "LIVRE")
        {
            string nom;
            flux >> nom;
            dossier.push_back(nom);
            livres.push_back(nom);
        }
        else if (mot == "SEANCE")
        {
            string action;
            while (flux >> action)
            {
                seance.push_back(action);
            }
        }
    }

    // la liste des moments : LANCEMENT, puis chaque action de la seance
    vector<string> moments;
    moments.push_back("LANCEMENT");
    for (int i = 0; i < (int)seance.size(); i++)
    {
        moments.push_back(seance[i]);
    }

    int essais = 0;
    int ajoutes = 0;
    bool termine = false;

    while (!termine)
    {
        essais++;
        bool manque = false;

        for (int m = 0; m < (int)moments.size() && !manque; m++)
        {
            // les besoins de ce moment, dans l'ordre des lignes BESOIN
            for (int b = 0; b < (int)besoinsNoms.size() && !manque; b++)
            {
                if (besoinsMoments[b] == moments[m])
                {
                    if (!estDansLaListe(dossier, besoinsNoms[b]))
                    {
                        // le premier fichier absent arrete l'essai
                        cout << "ESSAI " << essais << " " << moments[m]
                             << " MANQUE " << besoinsNoms[b] << endl;
                        dossier.push_back(besoinsNoms[b]);
                        ajoutes++;
                        manque = true;
                    }
                }
            }
        }

        if (!manque)
        {
            cout << "ESSAI " << essais << " OK" << endl;
            termine = true;
        }
    }

    // les risques : besoins dont le moment n'a jamais ete essaye et dont le fichier n'est pas livre
    vector<string> risques;
    for (int b = 0; b < (int)besoinsNoms.size(); b++)
    {
        bool momentEssaye = (besoinsMoments[b] == "LANCEMENT")
                            || estDansLaListe(seance, besoinsMoments[b]);

        if (!momentEssaye
            && !estDansLaListe(livres, besoinsNoms[b])
            && !estDansLaListe(risques, besoinsNoms[b]))
        {
            risques.push_back(besoinsNoms[b]);
        }
    }

    cout << "ESSAIS " << essais << endl;
    cout << "AJOUTES " << ajoutes << endl;

    if (risques.empty())
    {
        cout << "RISQUES AUCUN" << endl;
    }
    else
    {
        cout << "RISQUES";
        for (int i = 0; i < (int)risques.size(); i++)
        {
            cout << " " << risques[i];
        }
        cout << endl;
    }

    return 0;
}