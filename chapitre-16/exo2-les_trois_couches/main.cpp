#include <iostream>
#include <string>
#include <vector>

using namespace std;

// cherche la couche d'un composant, renvoie 0 s'il n'est pas declare
int trouverCouche(const vector<string>& noms, const vector<int>& couches, const string& nom)
{
    for (int i = 0; i < (int)noms.size(); i++)
    {
        if (noms[i] == nom)
        {
            return couches[i];
        }
    }
    return 0;
}

int main()
{
    // les composants declares
    vector<string> nomsComposants;
    vector<int> couchesComposants;

    // les lignes UTILISE et TESTE, gardees dans l'ordre
    vector<string> types;     // "UTILISE" ou "TESTE"
    vector<string> premiers;  // le composant a
    vector<string> seconds;   // le composant b ou le mot

    string type;
    while (cin >> type)
    {
        if (type == "COMPOSANT")
        {
            string nom;
            int couche;
            cin >> nom >> couche;
            nomsComposants.push_back(nom);
            couchesComposants.push_back(couche);
        }
        else
        {
            string a;
            string b;
            cin >> a >> b;
            types.push_back(type);
            premiers.push_back(a);
            seconds.push_back(b);
        }
    }

    // compteurs de composants par couche
    int couche1 = 0;
    int couche2 = 0;
    int couche3 = 0;
    for (int i = 0; i < (int)couchesComposants.size(); i++)
    {
        if (couchesComposants[i] == 1)
        {
            couche1++;
        }
        else if (couchesComposants[i] == 2)
        {
            couche2++;
        }
        else if (couchesComposants[i] == 3)
        {
            couche3++;
        }
    }

    int montees = 0;
    int gardeFous = 0;
    int inconnus = 0;
    vector<string> aRevoir;

    // on juge chaque ligne, maintenant que toutes les declarations sont lues
    for (int i = 0; i < (int)types.size(); i++)
    {
        string verdict;
        bool faute = false;
        int coucheA = trouverCouche(nomsComposants, couchesComposants, premiers[i]);

        if (types[i] == "UTILISE")
        {
            int coucheB = trouverCouche(nomsComposants, couchesComposants, seconds[i]);

            if (coucheA == 0 || coucheB == 0)
            {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (coucheA < coucheB)
            {
                verdict = "MONTEE";
                montees++;
                faute = true;
            }
            else
            {
                verdict = "OK";
            }
        }
        else // TESTE
        {
            if (coucheA == 0)
            {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (coucheA == 1 || coucheA == 2)
            {
                verdict = "GARDE_FOU";
                gardeFous++;
                faute = true;
            }
            else
            {
                verdict = "OK";
            }
        }

        cout << types[i] << " " << premiers[i] << " " << seconds[i] << " " << verdict << endl;

        // on retient le composant fautif une seule fois
        if (faute)
        {
            bool dejaVu = false;
            for (int j = 0; j < (int)aRevoir.size(); j++)
            {
                if (aRevoir[j] == premiers[i])
                {
                    dejaVu = true;
                }
            }
            if (!dejaVu)
            {
                aRevoir.push_back(premiers[i]);
            }
        }
    }

    cout << "COUCHE1 " << couche1 << endl;
    cout << "COUCHE2 " << couche2 << endl;
    cout << "COUCHE3 " << couche3 << endl;
    cout << "MONTEES " << montees << endl;
    cout << "GARDE_FOU " << gardeFous << endl;
    cout << "INCONNUS " << inconnus << endl;

    if (aRevoir.empty())
    {
        cout << "A_REVOIR AUCUN" << endl;
    }
    else
    {
        cout << "A_REVOIR";
        for (int i = 0; i < (int)aRevoir.size(); i++)
        {
            cout << " " << aRevoir[i];
        }
        cout << endl;
    }

    return 0;
}