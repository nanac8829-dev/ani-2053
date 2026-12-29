#include <iostream>
#include <string>
#include <vector>

using namespace std;

// les noeuds declares
vector<string> noeuds;

// les prises : numero du noeud, nom, type, et vrai si c'est une entree
vector<int> prisesNoeud;
vector<string> prisesNom;
vector<string> prisesType;
vector<bool> prisesEntree;

// les conversions lues : de -> vers
vector<string> conversionsDe;
vector<string> conversionsVers;

// les liens poses : noeud source, nom de la sortie, noeud cible, nom de l'entree, faute de type
vector<int> liensA;
vector<string> liensSortie;
vector<int> liensB;
vector<string> liensEntree;
vector<bool> liensFautif;

// cherche le numero d'un noeud, -1 s'il n'existe pas
int trouverNoeud(const string& nom)
{
    for (int i = 0; i < (int)noeuds.size(); i++)
    {
        if (noeuds[i] == nom)
        {
            return i;
        }
    }
    return -1;
}

// cherche une prise d'un noeud (entree ou sortie), -1 si elle n'existe pas
int trouverPrise(int noeud, const string& nom, bool entree)
{
    for (int i = 0; i < (int)prisesNom.size(); i++)
    {
        if (prisesNoeud[i] == noeud && prisesNom[i] == nom && prisesEntree[i] == entree)
        {
            return i;
        }
    }
    return -1;
}

// vrai si une conversion de "de" vers "vers" a deja ete lue
bool conversionExiste(const string& de, const string& vers)
{
    for (int i = 0; i < (int)conversionsDe.size(); i++)
    {
        if (conversionsDe[i] == de && conversionsVers[i] == vers)
        {
            return true;
        }
    }
    return false;
}

// vrai s'il existe deja un chemin de liens du noeud "depart" jusqu'au noeud "arrivee"
bool cheminExiste(int depart, int arrivee)
{
    vector<bool> vu(noeuds.size(), false);
    vector<int> pile;
    pile.push_back(depart);
    vu[depart] = true;

    while (!pile.empty())
    {
        int courant = pile.back();
        pile.pop_back();

        if (courant == arrivee)
        {
            return true;
        }

        for (int i = 0; i < (int)liensA.size(); i++)
        {
            if (liensA[i] == courant && !vu[liensB[i]])
            {
                vu[liensB[i]] = true;
                pile.push_back(liensB[i]);
            }
        }
    }
    return false;
}

int main()
{
    string politique;
    cin >> politique;

    string mot;
    while (cin >> mot)
    {
        if (mot == "NOEUD")
        {
            string nom;
            cin >> nom;
            noeuds.push_back(nom);
        }
        else if (mot == "ENTREE" || mot == "SORTIE")
        {
            string nomNoeud;
            string nomPrise;
            string type;
            cin >> nomNoeud >> nomPrise >> type;

            prisesNoeud.push_back(trouverNoeud(nomNoeud));
            prisesNom.push_back(nomPrise);
            prisesType.push_back(type);
            prisesEntree.push_back(mot == "ENTREE");
        }
        else if (mot == "CONVERSION")
        {
            string de;
            string vers;
            cin >> de >> vers;
            conversionsDe.push_back(de);
            conversionsVers.push_back(vers);
        }
        else if (mot == "LIER")
        {
            string nomA;
            string sortie;
            string nomB;
            string entree;
            cin >> nomA >> sortie >> nomB >> entree;

            string resultat = "";
            int a = trouverNoeud(nomA);
            int b = trouverNoeud(nomB);

            if (a == -1 || b == -1)
            {
                resultat = "REFUSE NOEUD_INCONNU";
            }
            else if (a == b)
            {
                resultat = "REFUSE MEME_NOEUD";
            }
            else
            {
                int priseSortie = trouverPrise(a, sortie, false);
                int priseEntree = trouverPrise(b, entree, true);

                if (priseSortie == -1 || priseEntree == -1)
                {
                    // sortie est une entree de a, ou entree est une sortie de b : mauvais sens
                    if (trouverPrise(a, sortie, true) != -1 || trouverPrise(b, entree, false) != -1)
                    {
                        resultat = "REFUSE SENS";
                    }
                    else
                    {
                        resultat = "REFUSE PRISE_INCONNUE";
                    }
                }
                else
                {
                    // controle des types
                    string typeSortie = prisesType[priseSortie];
                    string typeEntree = prisesType[priseEntree];
                    bool fauteDeType = false;
                    if (typeSortie != typeEntree && !conversionExiste(typeSortie, typeEntree))
                    {
                        fauteDeType = true;
                    }

                    if (fauteDeType && politique == "EMPECHER")
                    {
                        resultat = "REFUSE TYPE";
                    }
                    else if (cheminExiste(b, a))
                    {
                        resultat = "REFUSE BOUCLE";
                    }
                    else
                    {
                        // on pose le lien, en remplacant l'ancien lien de cette entree
                        bool remplace = false;
                        for (int i = 0; i < (int)liensA.size(); i++)
                        {
                            if (liensB[i] == b && liensEntree[i] == entree)
                            {
                                liensA.erase(liensA.begin() + i);
                                liensSortie.erase(liensSortie.begin() + i);
                                liensB.erase(liensB.begin() + i);
                                liensEntree.erase(liensEntree.begin() + i);
                                liensFautif.erase(liensFautif.begin() + i);
                                remplace = true;
                                break;
                            }
                        }

                        liensA.push_back(a);
                        liensSortie.push_back(sortie);
                        liensB.push_back(b);
                        liensEntree.push_back(entree);
                        liensFautif.push_back(fauteDeType);

                        if (fauteDeType && politique == "SIGNALER")
                        {
                            resultat = "ROUGE";
                        }
                        else
                        {
                            resultat = "ACCEPTE";
                        }

                        if (remplace)
                        {
                            resultat = resultat + " REMPLACE";
                        }
                    }
                }
            }

            cout << "LIER " << nomA << " " << sortie << " " << nomB << " " << entree
                 << " " << resultat << endl;
        }
    }

    // les compteurs
    int liens = (int)liensA.size();
    int fautifs = 0;
    for (int i = 0; i < (int)liensFautif.size(); i++)
    {
        if (liensFautif[i])
        {
            fautifs++;
        }
    }

    int signales = 0;
    if (politique == "SIGNALER")
    {
        signales = fautifs;
    }

    // l'ordre d'evaluation : des passes sur les noeuds
    int nbNoeuds = (int)noeuds.size();
    vector<bool> ecrit(nbNoeuds, false);
    vector<int> ordre;

    while ((int)ordre.size() < nbNoeuds)
    {
        int ecritsDansLaPasse = 0;

        for (int n = 0; n < nbNoeuds; n++)
        {
            if (ecrit[n])
            {
                continue;
            }

            // toutes les sources de n sont-elles deja ecrites ?
            bool pret = true;
            for (int i = 0; i < (int)liensA.size(); i++)
            {
                if (liensB[i] == n && !ecrit[liensA[i]])
                {
                    pret = false;
                }
            }

            if (pret)
            {
                ecrit[n] = true;
                ordre.push_back(n);
                ecritsDansLaPasse++;
            }
        }

        if (ecritsDansLaPasse == 0)
        {
            break; // securite : ne devrait jamais arriver, il n'y a pas de boucle
        }
    }

    cout << "LIENS " << liens << endl;
    cout << "FAUTIFS " << fautifs << endl;
    cout << "SIGNALES " << signales << endl;

    if (ordre.empty())
    {
        cout << "ORDRE AUCUN" << endl;
    }
    else
    {
        cout << "ORDRE";
        for (int i = 0; i < (int)ordre.size(); i++)
        {
            cout << " " << noeuds[ordre[i]];
        }
        cout << endl;
    }

    if (fautifs > 0)
    {
        cout << "EXECUTION ECHEC" << endl;
    }
    else
    {
        cout << "EXECUTION OK" << endl;
    }

    return 0;
}