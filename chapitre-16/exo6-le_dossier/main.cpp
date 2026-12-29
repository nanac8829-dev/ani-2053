#include <iostream>
#include <string>
#include <vector>

using namespace std;

// vrai si le texte se termine par la fin donnee
bool seTerminePar(const string& texte, const string& fin)
{
    if (texte.size() < fin.size())
    {
        return false;
    }
    return texte.substr(texte.size() - fin.size()) == fin;
}

// vrai si le texte commence par le debut donne
bool commencePar(const string& texte, const string& debut)
{
    if (texte.size() < debut.size())
    {
        return false;
    }
    return texte.substr(0, debut.size()) == debut;
}

// met un texte en minuscules
string enMinuscules(const string& texte)
{
    string resultat = texte;
    for (int i = 0; i < (int)resultat.size(); i++)
    {
        if (resultat[i] >= 'A' && resultat[i] <= 'Z')
        {
            resultat[i] = resultat[i] - 'A' + 'a';
        }
    }
    return resultat;
}

// vrai si le chemin est range sous un dossier nomme src (a n'importe quelle profondeur)
bool estSousSrc(const string& chemin)
{
    // on decoupe le chemin en morceaux separes par /
    vector<string> morceaux;
    string courant = "";
    for (int i = 0; i < (int)chemin.size(); i++)
    {
        if (chemin[i] == '/')
        {
            morceaux.push_back(courant);
            courant = "";
        }
        else
        {
            courant = courant + chemin[i];
        }
    }
    // le dernier morceau est le nom du fichier : on ne le regarde pas

    for (int i = 0; i < (int)morceaux.size(); i++)
    {
        if (morceaux[i] == "src")
        {
            return true;
        }
    }
    return false;
}

int main()
{
    int n = 0;
    cin >> n;

    vector<string> chemins;
    vector<int> lignes;
    for (int i = 0; i < n; i++)
    {
        string chemin;
        int nbLignes;
        cin >> chemin >> nbLignes;
        chemins.push_back(chemin);
        lignes.push_back(nbLignes);
    }

    int m = 0;
    cin >> m;

    vector<string> besoins;
    for (int i = 0; i < m; i++)
    {
        string besoin;
        cin >> besoin;
        besoins.push_back(besoin);
    }

    // ----- le programme : premier .exe a la racine -----
    string programme = "";
    bool programmeTrouve = false;
    for (int i = 0; i < n && !programmeTrouve; i++)
    {
        bool aLaRacine = (chemins[i].find('/') == string::npos);
        if (aLaRacine && seTerminePar(chemins[i], ".exe"))
        {
            programme = chemins[i];
            programmeTrouve = true;
        }
    }

    string ligneProgramme;
    bool programmeOk = false;
    if (!programmeTrouve)
    {
        ligneProgramme = "PROGRAMME MANQUE";
    }
    else if (programme == "a.exe" || enMinuscules(programme).find("debug") != string::npos)
    {
        ligneProgramme = "PROGRAMME DOUTEUX " + programme;
    }
    else
    {
        ligneProgramme = "PROGRAMME OK " + programme;
        programmeOk = true;
    }

    // ----- les besoins -----
    vector<string> absents;
    for (int i = 0; i < m; i++)
    {
        bool present = false;
        for (int j = 0; j < n; j++)
        {
            if (chemins[j] == besoins[i])
            {
                present = true;
            }
        }
        if (!present)
        {
            absents.push_back(besoins[i]);
        }
    }

    // ----- l'exemple -----
    bool exempleOk = false;
    for (int i = 0; i < n; i++)
    {
        if (commencePar(chemins[i], "exemples/")
            && chemins[i].size() > 9
            && chemins[i][chemins[i].size() - 1] != '/')
        {
            exempleOk = true;
        }
    }

    // ----- les trois textes a la racine (-1 = absent) -----
    int lignesLisezmoi = -1;
    int lignesManques = -1;
    int lignesContact = -1;
    for (int i = 0; i < n; i++)
    {
        if (chemins[i] == "LISEZMOI.txt" && lignesLisezmoi == -1)
        {
            lignesLisezmoi = lignes[i];
        }
        if (chemins[i] == "MANQUES.txt" && lignesManques == -1)
        {
            lignesManques = lignes[i];
        }
        if (chemins[i] == "CONTACT.txt" && lignesContact == -1)
        {
            lignesContact = lignes[i];
        }
    }

    string etatModeEmploi;
    if (lignesLisezmoi <= 0)
    {
        etatModeEmploi = "MANQUE";
    }
    else if (lignesLisezmoi > 11)
    {
        etatModeEmploi = "TROP_LONG";
    }
    else
    {
        etatModeEmploi = "OK";
    }

    string etatManques = "MANQUE";
    if (lignesManques >= 1)
    {
        etatManques = "OK";
    }

    string etatContact = "MANQUE";
    if (lignesContact >= 1)
    {
        etatContact = "OK";
    }

    // ----- les sources -----
    vector<string> sources;
    for (int i = 0; i < n; i++)
    {
        if (seTerminePar(chemins[i], ".cpp")
            || seTerminePar(chemins[i], ".h")
            || seTerminePar(chemins[i], ".hpp")
            || seTerminePar(chemins[i], ".inl")
            || estSousSrc(chemins[i]))
        {
            sources.push_back(chemins[i]);
        }
    }

    // ----- l'affichage -----
    cout << ligneProgramme << endl;

    if (absents.empty())
    {
        cout << "BESOINS OK" << endl;
    }
    else
    {
        cout << "BESOINS MANQUE";
        for (int i = 0; i < (int)absents.size(); i++)
        {
            cout << " " << absents[i];
        }
        cout << endl;
    }

    if (exempleOk)
    {
        cout << "EXEMPLE OK" << endl;
    }
    else
    {
        cout << "EXEMPLE MANQUE" << endl;
    }

    cout << "MODE_D_EMPLOI " << etatModeEmploi << endl;
    cout << "MANQUES " << etatManques << endl;
    cout << "CONTACT " << etatContact << endl;

    cout << "SOURCES " << sources.size() << endl;

    if (sources.empty())
    {
        cout << "A_RETIRER AUCUN" << endl;
    }
    else
    {
        cout << "A_RETIRER";
        for (int i = 0; i < (int)sources.size(); i++)
        {
            cout << " " << sources[i];
        }
        cout << endl;
    }

    // ----- le verdict -----
    if (programmeOk && absents.empty() && exempleOk
        && etatModeEmploi == "OK" && etatManques == "OK" && etatContact == "OK"
        && sources.empty())
    {
        cout << "VERDICT LIVRABLE" << endl;
    }
    else
    {
        cout << "VERDICT A_REPRENDRE" << endl;
    }

    return 0;
}