#include <iostream>
#include <string>
#include <vector>

using namespace std;

// les trois listes de mots (en minuscules, accents compris)
const int NB_EXCUSES = 7;
const string EXCUSES[NB_EXCUSES] = {
    "désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"
};

const int NB_PROMESSES = 6;
const string PROMESSES[NB_PROMESSES] = {
    "bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"
};

const int NB_JARGONS = 10;
const string JARGONS[NB_JARGONS] = {
    "texture", "sérialiser", "sérialisation", "importer", "instance",
    "compiler", "pointeur", "mémoire", "bibliothèque", "shader"
};

// vrai si la ligne est vide ou faite seulement d'espaces
bool ligneVide(const string& ligne)
{
    for (int i = 0; i < (int)ligne.size(); i++)
    {
        char c = ligne[i];
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
        {
            return false;
        }
    }
    return true;
}

// vrai si le mot est une annee : 4 chiffres exactement, qui commencent par 20
bool estUneAnnee(const string& mot)
{
    if (mot.size() != 4)
    {
        return false;
    }
    for (int i = 0; i < 4; i++)
    {
        if (mot[i] < '0' || mot[i] > '9')
        {
            return false;
        }
    }
    return mot[0] == '2' && mot[1] == '0';
}

// regarde un mot entier et leve les drapeaux des fautes qu'il porte
void verifierMot(const string& mot, bool& excuse, bool& promesse, bool& jargon)
{
    if (mot == "")
    {
        return;
    }

    for (int i = 0; i < NB_EXCUSES; i++)
    {
        if (mot == EXCUSES[i])
        {
            excuse = true;
        }
    }
    for (int i = 0; i < NB_PROMESSES; i++)
    {
        if (mot == PROMESSES[i])
        {
            promesse = true;
        }
    }
    if (estUneAnnee(mot))
    {
        promesse = true;
    }
    for (int i = 0; i < NB_JARGONS; i++)
    {
        if (mot == JARGONS[i])
        {
            jargon = true;
        }
    }
}

int main()
{
    int nbLignes = 0;
    int nbExcuses = 0;
    int nbPromesses = 0;
    int nbJargons = 0;
    int lignesFautives = 0;

    string ligne;
    while (getline(cin, ligne))
    {
        if (ligneVide(ligne))
        {
            continue; // une ligne vide n'a pas de numero
        }

        nbLignes++;

        bool excuse = false;
        bool promesse = false;
        bool jargon = false;

        string mot = "";
        int i = 0;
        int taille = (int)ligne.size();

        while (i < taille)
        {
            unsigned char c = (unsigned char)ligne[i];

            if (c < 128)
            {
                // caractere ASCII : lettre ou chiffre => dans le mot, sinon on coupe
                if (c >= 'A' && c <= 'Z')
                {
                    mot = mot + (char)(c - 'A' + 'a');
                }
                else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
                {
                    mot = mot + (char)c;
                }
                else
                {
                    verifierMot(mot, excuse, promesse, jargon);
                    mot = "";
                }
                i = i + 1;
            }
            else
            {
                // caractere UTF-8 sur plusieurs octets
                int longueur = 1;
                if (c >= 0xF0)
                {
                    longueur = 4;
                }
                else if (c >= 0xE0)
                {
                    longueur = 3;
                }
                else if (c >= 0xC0)
                {
                    longueur = 2;
                }

                bool estUneLettre = false;
                if (longueur == 2 && i + 1 < taille)
                {
                    unsigned char d = (unsigned char)ligne[i + 1];
                    if (c == 0xC3 && d != 0x97 && d != 0xB7)
                    {
                        estUneLettre = true; // lettres accentuees (sauf x et division)
                    }
                    else if (c == 0xC5 && (d == 0x92 || d == 0x93 || d == 0xB8))
                    {
                        estUneLettre = true; // Œ, œ, Ÿ
                    }
                    else if (c == 0xCC || (c == 0xCD && d <= 0xAF))
                    {
                        estUneLettre = true; // accent combinant colle a la lettre
                    }
                }

                if (estUneLettre)
                {
                    mot = mot + ligne.substr(i, 2);
                }
                else
                {
                    // autre symbole (guillemet, apostrophe courbe...) : il coupe le mot
                    verifierMot(mot, excuse, promesse, jargon);
                    mot = "";
                }

                i = i + longueur;
            }
        }

        // dernier mot de la ligne
        verifierMot(mot, excuse, promesse, jargon);

        // on ecrit le resultat de la ligne
        cout << nbLignes;
        if (!excuse && !promesse && !jargon)
        {
            cout << " OK";
        }
        else
        {
            if (excuse)
            {
                cout << " EXCUSE";
                nbExcuses++;
            }
            if (promesse)
            {
                cout << " PROMESSE";
                nbPromesses++;
            }
            if (jargon)
            {
                cout << " JARGON";
                nbJargons++;
            }
            lignesFautives++;
        }
        cout << endl;
    }

    string longueur = "OK";
    if (nbLignes > 20)
    {
        longueur = "TROP_LONG";
    }

    string verdict;
    if (nbLignes == 0)
    {
        verdict = "VIDE";
    }
    else if (lignesFautives == 0 && longueur == "OK")
    {
        verdict = "HONNETE";
    }
    else
    {
        verdict = "A_RECRIRE";
    }

    cout << "LIGNES " << nbLignes << endl;
    cout << "EXCUSES " << nbExcuses << endl;
    cout << "PROMESSES " << nbPromesses << endl;
    cout << "JARGONS " << nbJargons << endl;
    cout << "LONGUEUR " << longueur << endl;
    cout << "VERDICT " << verdict << endl;

    return 0;
}