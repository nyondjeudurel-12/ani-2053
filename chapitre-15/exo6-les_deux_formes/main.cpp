#include <iostream>
#include <string>

using namespace std;

int main()
{
    unsigned long long elements;
    unsigned long long taille;

    // Lecture de la planche initiale.
    cin >> elements >> taille;

    int m;
    cin >> m;

    unsigned long long totalInverse = 0;
    unsigned long long totalInstantane = 0;

    int inversesAEcrire = 0;
    int plusCheres = 0;

    // Mémorise les genres d'opérations déjà rencontrés.
    bool deplacerVu = false;
    bool tournerVu = false;
    bool reordonnerVu = false;
    bool supprimerVu = false;
    bool rangerVu = false;
    bool ajouterVu = false;

    for (int i = 0; i < m; i++)
    {
        string operation;
        unsigned long long k = 0;

        cin >> operation;

        // Certaines opérations possèdent un paramètre k.
        if (operation != "REORDONNER")
        {
            cin >> k;
        }

        unsigned long long inverse = 0;

        // Calcule le coût de la commande inverse.
        if (operation == "DEPLACER")
        {
            inverse = 8ULL + 4ULL * k;

            if (!deplacerVu)
            {
                deplacerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "TOURNER")
        {
            inverse = 4ULL + 4ULL * k;

            if (!tournerVu)
            {
                tournerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "REORDONNER")
        {
            inverse = 8ULL;

            if (!reordonnerVu)
            {
                reordonnerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "SUPPRIMER")
        {
            inverse = k * (taille + 4ULL);

            if (!supprimerVu)
            {
                supprimerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "RANGER")
        {
            inverse = 12ULL * k;

            if (!rangerVu)
            {
                rangerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "AJOUTER")
        {
            inverse = 4ULL * k;

            if (!ajouterVu)
            {
                ajouterVu = true;
                inversesAEcrire++;
            }
        }

        // L'instantané copie l'état avant l'opération.
        unsigned long long instantane = elements * taille;

        // Compare les deux méthodes.
        string retenu;

        if (inverse < instantane)
        {
            retenu = "INVERSE";
        }
        else
        {
            retenu = "INSTANTANE";
            plusCheres++;
        }

        // Affiche le résultat de l'opération.
        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU " << retenu << "\n";

        // Additionne les coûts totaux.
        totalInverse += inverse;
        totalInstantane += instantane;

        // Met à jour le nombre d'éléments.
        if (operation == "SUPPRIMER")
        {
            elements -= k;
        }
        else if (operation == "AJOUTER")
        {
            elements += k;
        }
    }

    // Affichage des cinq résultats finaux.
    cout << "TOTAL_INVERSE " << totalInverse << "\n";
    cout << "TOTAL_INSTANTANE " << totalInstantane << "\n";
    cout << "INVERSES_A_ECRIRE " << inversesAEcrire << "\n";
    cout << "PLUS_CHERES " << plusCheres << "\n";
    cout << "ELEMENTS " << elements << "\n";

    return 0;
}