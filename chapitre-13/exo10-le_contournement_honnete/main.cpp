#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int nombreDescendre = 0;
    int nombreContourner = 0;
    int nombreChercher = 0;
    int nombreHonnetes = 0;

    for (int i = 0; i < n; ++i)
    {
        string nom;
        string etiquette;
        string droit;
        string temoin;
        string genre;
        string commentaire;
        string reversible;
        string retrait;

        int correction;
        int livraison;
        int fichiers;

        // Lire le nom et les informations du défaut.
        cin >> nom;

        cin >> etiquette >> droit;
        cin >> etiquette >> temoin;
        cin >> etiquette >> genre;
        cin >> etiquette >> correction;
        cin >> etiquette >> livraison;
        cin >> etiquette >> fichiers;
        cin >> etiquette >> commentaire;
        cin >> etiquette >> reversible;
        cin >> etiquette >> retrait;

        string decision;

        // Déterminer la décision en respectant l'ordre des règles.
        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        else
        {
            decision = "DESCENDRE";
        }

        cout << nom << " " << decision;

        // Évaluer la qualité uniquement en cas de contournement.
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET")
        {
            ++nombreContourner;

            string qualite;

            // Le commentaire est vérifié en premier.
            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
                ++nombreHonnetes;
            }

            cout << " " << qualite;
        }

        // Annoncer les défauts de conception, sauf pour CHERCHER.
        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            cout << " ANNONCER";
        }

        cout << '\n';

        // Compter les décisions qui ne sont pas des contournements.
        if (decision == "DESCENDRE")
        {
            ++nombreDescendre;
        }
        else if (decision == "CHERCHER")
        {
            ++nombreChercher;
        }
    }

    // Afficher les quatre statistiques finales.
    cout << "DESCENDRE " << nombreDescendre << '\n';
    cout << "CONTOURNER " << nombreContourner << '\n';
    cout << "CHERCHER " << nombreChercher << '\n';
    cout << "HONNETES " << nombreHonnetes << '\n';

    return 0;
}