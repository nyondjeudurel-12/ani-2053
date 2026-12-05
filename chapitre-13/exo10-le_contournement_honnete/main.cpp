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
    int nombreHonnêtes = 0;

    for (int i = 0; i < n; ++i)
    {
        string nom;
        string droit;
        string temoin;
        string genre;
        string commentaire;
        string reversible;
        string retrait;

        int correction;
        int livraison;
        int fichiers;

        // Lire les informations du défaut.
        cin >> nom;
        cin >> droit >> droit;
        cin >> temoin >> temoin;
        cin >> genre >> genre;
        cin >> correction >> correction;
        cin >> livraison >> livraison;
        cin >> fichiers >> fichiers;
        cin >> commentaire >> commentaire;
        cin >> reversible >> reversible;
        cin >> retrait >> retrait;

        string decision;

        // Appliquer les règles de décision dans le bon ordre.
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

        // Compter et évaluer les décisions de contournement.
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
                ++nombreHonnêtes;
            }

            cout << " " << qualite;
        }

        // Annoncer les défauts de conception, sauf si l'on cherche.
        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            cout << " ANNONCER";
        }

        cout << '\n';

        // Compter les autres décisions.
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
    cout << "HONNETES " << nombreHonnêtes << '\n';

    return 0;
}