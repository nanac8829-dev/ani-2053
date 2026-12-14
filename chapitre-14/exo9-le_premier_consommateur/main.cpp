#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

int main()
{
    vector<string> offres;      // les noms offerts par le moteur
    vector<string> noms;        // les noms calcules, dans l'ordre de premiere apparition
    vector<int> compteurs;      // nombre de lignes CALCULE pour chaque nom
    int appels = 0;

    string ligne;
    while (getline(cin, ligne))
    {
        // on enleve un eventuel retour chariot (\r) en fin de ligne
        if (!ligne.empty() && ligne[ligne.size() - 1] == '\r')
        {
            ligne.erase(ligne.size() - 1);
        }

        // on decoupe la ligne en mots
        istringstream flux(ligne);
        string mot1;
        string mot2;
        string mot3;
        flux >> mot1 >> mot2 >> mot3;

        if (mot1 == "")
        {
            continue; // ligne vide : on l'ignore
        }

        if (mot1 == "OFFRE")
        {
            offres.push_back(mot2);
        }
        else if (mot2 == "CALCULE")
        {
            // on cherche si ce nom existe deja
            int position = -1;
            for (int i = 0; i < (int)noms.size(); i++)
            {
                if (noms[i] == mot3)
                {
                    position = i;
                }
            }

            if (position == -1)
            {
                noms.push_back(mot3);
                compteurs.push_back(1);
            }
            else
            {
                compteurs[position] = compteurs[position] + 1;
            }
        }
        else if (mot2 == "APPELLE")
        {
            appels++;
        }
    }

    int manques = 0;
    int doublons = 0;
    string premierManque = "AUCUN";
    int meilleurCompteur = 0;

    for (int i = 0; i < (int)noms.size(); i++)
    {
        // le moteur offre-t-il ce nom ?
        bool offert = false;
        for (int j = 0; j < (int)offres.size(); j++)
        {
            if (offres[j] == noms[i])
            {
                offert = true;
            }
        }

        if (offert)
        {
            cout << noms[i] << " DOUBLON " << compteurs[i] << endl;
            doublons++;
        }
        else
        {
            cout << noms[i] << " MANQUE " << compteurs[i] << endl;
            manques++;

            // ">" strict : en cas d'egalite, le premier apparu reste
            if (compteurs[i] > meilleurCompteur)
            {
                meilleurCompteur = compteurs[i];
                premierManque = noms[i];
            }
        }
    }

    cout << "APPELS " << appels << endl;
    cout << "MANQUES " << manques << endl;
    cout << "DOUBLONS " << doublons << endl;
    cout << "PREMIER_MANQUE " << premierManque << endl;

    return 0;
}