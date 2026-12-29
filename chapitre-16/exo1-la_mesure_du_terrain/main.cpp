#include <iostream>
#include <string>
#include <vector>

using namespace std;

// cherche le numero d'un fichier a partir de son nom
int trouverFichier(const vector<string>& noms, const string& nom)
{
    for (int i = 0; i < (int)noms.size(); i++)
    {
        if (noms[i] == nom)
        {
            return i;
        }
    }
    return -1;
}

int main()
{
    int n = 0;
    cin >> n;

    vector<string> noms;
    vector<string> lieux;
    vector<long long> lignes;

    for (int i = 0; i < n; i++)
    {
        string nom;
        string lieu;
        long long nbLignes;
        cin >> nom >> lieu >> nbLignes;
        noms.push_back(nom);
        lieux.push_back(lieu);
        lignes.push_back(nbLignes);
    }

    int m = 0;
    cin >> m;

    // inclus[a] contient la liste des fichiers inclus par a
    vector<vector<int> > inclus(n);
    // estInclus[b] vaut true si au moins un fichier inclut b
    vector<bool> estInclus(n, false);

    for (int i = 0; i < m; i++)
    {
        string a;
        string b;
        cin >> a >> b;
        int numA = trouverFichier(noms, a);
        int numB = trouverFichier(noms, b);
        inclus[numA].push_back(numB);
        estInclus[numB] = true;
    }

    // total des lignes de tous les fichiers
    long long total = 0;
    for (int i = 0; i < n; i++)
    {
        total = total + lignes[i];
    }

    long long entrees = 0;           // somme des SEUL des points d'entree
    int meilleur = -1;               // numero du point d'entree au plus grand AVEC
    long long meilleurAvec = 0;

    // les points d'entree, dans l'ordre de l'entree
    for (int i = 0; i < n; i++)
    {
        if (estInclus[i])
        {
            continue; // ce n'est pas un point d'entree
        }

        // parcours de tout ce qu'atteint le fichier i
        vector<bool> vu(n, false);
        vector<int> pile;
        pile.push_back(i);
        vu[i] = true;
        long long avec = 0;

        while (!pile.empty())
        {
            int courant = pile.back();
            pile.pop_back();
            avec = avec + lignes[courant];

            for (int k = 0; k < (int)inclus[courant].size(); k++)
            {
                int suivant = inclus[courant][k];
                if (!vu[suivant])
                {
                    vu[suivant] = true;
                    pile.push_back(suivant);
                }
            }
        }

        cout << noms[i] << " SEUL " << lignes[i] << " AVEC " << avec << endl;
        entrees = entrees + lignes[i];

        // ">" strict : a egalite, le premier reste
        if (meilleur == -1 || avec > meilleurAvec)
        {
            meilleur = i;
            meilleurAvec = avec;
        }
    }

    // les lieux, dans l'ordre de leur premiere apparition
    vector<string> listeLieux;
    vector<long long> totauxLieux;
    for (int i = 0; i < n; i++)
    {
        int position = -1;
        for (int j = 0; j < (int)listeLieux.size(); j++)
        {
            if (listeLieux[j] == lieux[i])
            {
                position = j;
            }
        }

        if (position == -1)
        {
            listeLieux.push_back(lieux[i]);
            totauxLieux.push_back(lignes[i]);
        }
        else
        {
            totauxLieux[position] = totauxLieux[position] + lignes[i];
        }
    }

    for (int j = 0; j < (int)listeLieux.size(); j++)
    {
        cout << "LIEU " << listeLieux[j] << " " << totauxLieux[j] << endl;
    }

    long long cachees = total - entrees;

    string commencerPar = "AUCUN";
    long long part = 0;
    if (meilleur != -1)
    {
        commencerPar = noms[meilleur];
        if (total > 0)
        {
            part = 100 * meilleurAvec / total; // division entiere = arrondi inferieur
        }
    }

    cout << "TOTAL " << total << endl;
    cout << "ENTREES " << entrees << endl;
    cout << "CACHEES " << cachees << endl;
    cout << "COMMENCER_PAR " << commencerPar << endl;
    cout << "PART " << part << endl;

    return 0;
}