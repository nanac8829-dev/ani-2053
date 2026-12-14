#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<int> minutes;        // la minute de chaque ligne
    vector<string> actions;     // l'action de chaque ligne (FIN comprise)

    int minute;
    string action;
    while (cin >> minute >> action)
    {
        minutes.push_back(minute);
        actions.push_back(action);
        if (action == "FIN")
        {
            break; // on s'arrete a la ligne FIN
        }
    }

    int nbLignes = (int)actions.size();

    int dureeMesure = 0;
    int dureeCarte = 0;
    int dureeListe = 0;
    int dureeProposition = 0;
    int dureeSource = 0;

    // positions des premieres apparitions (-1 = jamais apparu)
    int premiereMesure = -1;
    int premiereCarte = -1;
    int premiereListe = -1;
    int premiereProposition = -1;

    // on parcourt toutes les lignes sauf la derniere (FIN)
    for (int i = 0; i < nbLignes - 1; i++)
    {
        int duree = minutes[i + 1] - minutes[i];

        if (actions[i] == "MESURE")
        {
            dureeMesure = dureeMesure + duree;
            if (premiereMesure == -1)
            {
                premiereMesure = i;
            }
        }
        else if (actions[i] == "CARTE")
        {
            dureeCarte = dureeCarte + duree;
            if (premiereCarte == -1)
            {
                premiereCarte = i;
            }
        }
        else if (actions[i] == "LISTE")
        {
            dureeListe = dureeListe + duree;
            if (premiereListe == -1)
            {
                premiereListe = i;
            }
        }
        else if (actions[i] == "PROPOSITION")
        {
            dureeProposition = dureeProposition + duree;
            if (premiereProposition == -1)
            {
                premiereProposition = i;
            }
        }
        else if (actions[i] == "SOURCE")
        {
            dureeSource = dureeSource + duree;
        }
    }

    // durees des SOURCE qui commencent avant la premiere CARTE
    int sourceAvantCarte = 0;
    for (int i = 0; i < nbLignes - 1; i++)
    {
        if (actions[i] == "SOURCE")
        {
            // sans carte, toutes les SOURCE comptent
            if (premiereCarte == -1 || i < premiereCarte)
            {
                sourceAvantCarte = sourceAvantCarte + (minutes[i + 1] - minutes[i]);
            }
        }
    }

    // nombre de pas apparus au moins une fois
    int livrables = 0;
    if (premiereMesure != -1)
    {
        livrables++;
    }
    if (premiereCarte != -1)
    {
        livrables++;
    }
    if (premiereListe != -1)
    {
        livrables++;
    }
    if (premiereProposition != -1)
    {
        livrables++;
    }

    // temps total : minute de FIN moins minute de la premiere ligne
    int temps = 0;
    if (nbLignes > 0)
    {
        temps = minutes[nbLignes - 1] - minutes[0];
    }

    // le verdict : la premiere regle qui s'applique
    string verdict;
    if (livrables < 4)
    {
        verdict = "INCOMPLET";
    }
    else if (!(premiereMesure < premiereCarte
               && premiereCarte < premiereListe
               && premiereListe < premiereProposition))
    {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0)
    {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120)
    {
        verdict = "HORS_TEMPS";
    }
    else
    {
        verdict = "METHODE_TENUE";
    }

    cout << "MESURE " << dureeMesure << endl;
    cout << "CARTE " << dureeCarte << endl;
    cout << "LISTE " << dureeListe << endl;
    cout << "PROPOSITION " << dureeProposition << endl;
    cout << "SOURCE " << dureeSource << endl;
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << endl;
    cout << "LIVRABLES " << livrables << endl;
    cout << "TEMPS " << temps << endl;
    cout << "VERDICT " << verdict << endl;

    return 0;
}