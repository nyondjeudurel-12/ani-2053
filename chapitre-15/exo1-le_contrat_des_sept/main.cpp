#include <iostream>
#include <string>
using namespace std;

struct Contrat
{
    string format;
    string propriete;
    string etat;
};

int main()
{
    int n;
    cin >> n;

    // Lecture des informations du contrat.
    Contrat contrats[1000];

    for (int i = 0; i < n; i++)
    {
        cin >> contrats[i].format
            >> contrats[i].propriete
            >> contrats[i].etat;
    }

    int m;
    cin >> m;

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;

    // Mémorise les formats à documenter sans doublons.
    string formats[1000];
    int nombreFormats = 0;

    for (int i = 0; i < m; i++)
    {
        string format, propriete;
        cin >> format >> propriete;

        string verdict = "MUET";
        bool trouve = false;

        // Recherche le couple exact dans le contrat.
        for (int j = 0; j < n; j++)
        {
            if (contrats[j].format == format &&
                contrats[j].propriete == propriete)
            {
                trouve = true;

                if (contrats[j].etat == "LU")
                    verdict = "PORTE";
                else if (contrats[j].etat == "FORMAT_NON")
                    verdict = "PERDU_DEFINITIF";
                else if (contrats[j].etat == "CHARGEUR_NON")
                    verdict = "PERDU_REVISABLE";

                break;
            }
        }

        cout << format << " " << propriete
             << " " << verdict << "\n";

        // Mise à jour des compteurs.
        if (verdict == "PORTE")
            portees++;
        else if (verdict == "PERDU_DEFINITIF")
            definitives++;
        else if (verdict == "PERDU_REVISABLE")
            revisables++;
        else
        {
            muettes++;

            // Ajoute le format uniquement s'il est nouveau.
            bool dejaPresent = false;

            for (int j = 0; j < nombreFormats; j++)
            {
                if (formats[j] == format)
                {
                    dejaPresent = true;
                    break;
                }
            }

            if (!dejaPresent)
                formats[nombreFormats++] = format;
        }
    }

    // Affichage des statistiques.
    cout << "PORTEES " << portees << "\n";
    cout << "DEFINITIVES " << definitives << "\n";
    cout << "REVISABLES " << revisables << "\n";
    cout << "MUETTES " << muettes << "\n";

    cout << "A_DOCUMENTER";

    if (nombreFormats == 0)
        cout << " AUCUN";
    else
    {
        for (int i = 0; i < nombreFormats; i++)
            cout << " " << formats[i];
    }

    cout << "\n";

    return 0;
}