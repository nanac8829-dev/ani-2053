#include <iostream>
#include <string>
#include <vector>

using namespace std;

// les corrections, dans l'ordre de leur premiere note gardee
vector<string> correctionsNoms;
vector<int> correctionsValeurs;
vector<int> correctionsCouts;

// vrai si la correction i doit passer avant la correction j dans ENSUITE :
// plus grande valeur d'abord, puis plus petit cout, puis ordre de place
bool passeAvant(int i, int j)
{
    if (correctionsValeurs[i] != correctionsValeurs[j])
    {
        return correctionsValeurs[i] > correctionsValeurs[j];
    }
    if (correctionsCouts[i] != correctionsCouts[j])
    {
        return correctionsCouts[i] < correctionsCouts[j];
    }
    return i < j;
}

// affiche une ligne "TITRE nom1 nom2 ..." ou "TITRE AUCUN"
void afficherListe(const string& titre, const vector<string>& noms)
{
    cout << titre;
    if (noms.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (int i = 0; i < (int)noms.size(); i++)
        {
            cout << " " << noms[i];
        }
    }
    cout << endl;
}

int main()
{
    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandons = 0;
    int annulations = 0;
    string premiereAnnulation = "AUCUNE";
    vector<string> abandonsNoms;

    string heure;
    string genre;
    int secondes;
    int valeur;
    int cout_;
    string nom;

    while (cin >> heure >> genre >> secondes >> valeur >> cout_ >> nom)
    {
        // une hesitation de moins de 3 secondes est oubliee entierement
        if (genre == "HESITATION" && secondes < 3)
        {
            continue;
        }

        notes++;

        if (genre == "HESITATION")
        {
            hesitations++;
        }
        else if (genre == "QUESTION")
        {
            questions++;
        }
        else if (genre == "CONTOURNEMENT")
        {
            contournements++;
        }
        else if (genre == "NON_ESSAYE")
        {
            nonEssayes++;
        }
        else if (genre == "ABANDON")
        {
            abandons++;
            abandonsNoms.push_back(nom);
        }
        else if (genre == "ANNULATION")
        {
            annulations++;
            if (premiereAnnulation == "AUCUNE")
            {
                premiereAnnulation = heure;
            }
        }

        // la correction de cette note : on la cree ou on la met a jour
        int position = -1;
        for (int i = 0; i < (int)correctionsNoms.size(); i++)
        {
            if (correctionsNoms[i] == nom)
            {
                position = i;
            }
        }

        if (position == -1)
        {
            correctionsNoms.push_back(nom);
            correctionsValeurs.push_back(valeur);
            correctionsCouts.push_back(cout_);
        }
        else if (valeur > correctionsValeurs[position])
        {
            correctionsValeurs[position] = valeur; // on garde la plus grande valeur
        }
    }

    // JOUR_MEME : cout 5 ou moins, dans l'ordre de place
    vector<string> jourMeme;
    // ENSUITE : les autres, a ranger
    vector<int> ensuite;

    for (int i = 0; i < (int)correctionsNoms.size(); i++)
    {
        if (correctionsCouts[i] <= 5)
        {
            jourMeme.push_back(correctionsNoms[i]);
        }
        else
        {
            ensuite.push_back(i);
        }
    }

    // tri simple (a bulles) des corrections restantes
    for (int a = 0; a < (int)ensuite.size(); a++)
    {
        for (int b = 0; b + 1 < (int)ensuite.size() - a; b++)
        {
            if (passeAvant(ensuite[b + 1], ensuite[b]))
            {
                int temporaire = ensuite[b];
                ensuite[b] = ensuite[b + 1];
                ensuite[b + 1] = temporaire;
            }
        }
    }

    vector<string> ensuiteNoms;
    for (int i = 0; i < (int)ensuite.size(); i++)
    {
        ensuiteNoms.push_back(correctionsNoms[ensuite[i]]);
    }

    cout << "NOTES " << notes << endl;
    cout << "HESITATIONS " << hesitations << endl;
    cout << "QUESTIONS " << questions << endl;
    cout << "CONTOURNEMENTS " << contournements << endl;
    cout << "NON_ESSAYES " << nonEssayes << endl;
    cout << "ABANDONS " << abandons << endl;
    cout << "ANNULATIONS " << annulations << endl;
    cout << "PREMIERE_ANNULATION " << premiereAnnulation << endl;
    afficherListe("LE_PLUS_GRAVE", abandonsNoms);
    afficherListe("JOUR_MEME", jourMeme);
    afficherListe("ENSUITE", ensuiteNoms);

    return 0;
}