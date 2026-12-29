#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int n = 0;
    cin >> n;

    // le contrat : un format, une propriete et un etat par ligne
    vector<string> contratFormats;
    vector<string> contratProprietes;
    vector<string> contratEtats;

    for (int i = 0; i < n; i++)
    {
        string format;
        string propriete;
        string etat;
        cin >> format >> propriete >> etat;
        contratFormats.push_back(format);
        contratProprietes.push_back(propriete);
        contratEtats.push_back(etat);
    }

    int m = 0;
    cin >> m;

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;
    vector<string> aDocumenter;

    for (int i = 0; i < m; i++)
    {
        string format;
        string propriete;
        cin >> format >> propriete;

        // on cherche le couple FORMAT PROPRIETE dans le contrat
        int position = -1;
        for (int j = 0; j < n; j++)
        {
            if (contratFormats[j] == format && contratProprietes[j] == propriete)
            {
                position = j;
            }
        }

        string verdict;
        if (position == -1)
        {
            verdict = "MUET";
            muettes++;

            // on retient le format une seule fois
            bool dejaVu = false;
            for (int j = 0; j < (int)aDocumenter.size(); j++)
            {
                if (aDocumenter[j] == format)
                {
                    dejaVu = true;
                }
            }
            if (!dejaVu)
            {
                aDocumenter.push_back(format);
            }
        }
        else if (contratEtats[position] == "LU")
        {
            verdict = "PORTE";
            portees++;
        }
        else if (contratEtats[position] == "FORMAT_NON")
        {
            verdict = "PERDU_DEFINITIF";
            definitives++;
        }
        else
        {
            verdict = "PERDU_REVISABLE";
            revisables++;
        }

        cout << format << " " << propriete << " " << verdict << endl;
    }

    cout << "PORTEES " << portees << endl;
    cout << "DEFINITIVES " << definitives << endl;
    cout << "REVISABLES " << revisables << endl;
    cout << "MUETTES " << muettes << endl;

    if (aDocumenter.empty())
    {
        cout << "A_DOCUMENTER AUCUN" << endl;
    }
    else
    {
        cout << "A_DOCUMENTER";
        for (int i = 0; i < (int)aDocumenter.size(); i++)
        {
            cout << " " << aDocumenter[i];
        }
        cout << endl;
    }

    return 0;
}