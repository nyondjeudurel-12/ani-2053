#include <iostream>

#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

int main()
{
    // Créer les deux composants avec un intervalle de 60 secondes.
    nkref::NkRefAutosave depuisSauvegarde(60.0f);
    nkref::NkRefAutosaveModif depuisModification(60.0f);

    // Test qui distingue les deux sémantiques.
    for (int i = 0; i < 600; ++i)
    {
        depuisSauvegarde.Tick(1.0f);
        depuisModification.Tick(1.0f);
    }

    // Signaler une modification après les 600 secondes.
    depuisSauvegarde.Touch();
    depuisModification.Touch();

    bool resultatSauvegarde = depuisSauvegarde.Tick(1.0f);
    bool resultatModification = depuisModification.Tick(1.0f);

    std::cout << "distinguishes : save OK ("
              << (resultatSauvegarde ? "true" : "false")
              << "), change FAILED ("
              << (resultatModification ? "true" : "false")
              << ")\n";

    // Rejouer le scénario du déjeuner pour chaque sémantique.
    nkref::NkRefAutosave scenarioSauvegarde(60.0f);
    nkref::NkRefAutosaveModif scenarioModification(60.0f);

    int secoursSauvegarde = 0;
    int secoursModification = 0;

    for (int i = 1; i <= 3600; ++i)
    {
        // La modification arrive juste avant l'appel 150.
        if (i == 150)
        {
            scenarioSauvegarde.Touch();
            scenarioModification.Touch();
        }

        // La sémantique depuis la dernière sauvegarde.
        if (scenarioSauvegarde.Tick(1.0f))
        {
            if (secoursSauvegarde == 0)
            {
                secoursSauvegarde = i;
            }

            scenarioSauvegarde.Saved();
        }

        // La sémantique depuis la dernière modification.
        if (scenarioModification.Tick(1.0f))
        {
            if (secoursModification == 0)
            {
                secoursModification = i;
            }

            scenarioModification.Saved();
        }
    }

    // Calculer les fenêtres de perte.
    int fenetreSauvegarde = secoursSauvegarde - 150;
    int fenetreModification = secoursModification - 150;

    // Afficher les résultats de la première sémantique.
    std::cout << "since the save : touch 150, backup "
              << secoursSauvegarde
              << ", window " << fenetreSauvegarde
              << ", before leaving : "
              << (secoursSauvegarde <= 170 ? "yes" : "no")
              << "\n";

    // Afficher les résultats de la deuxième sémantique.
    std::cout << "since the change : touch 150, backup "
              << secoursModification
              << ", window " << fenetreModification
              << ", before leaving : "
              << (secoursModification <= 170 ? "yes" : "no")
              << "\n";

    return 0;
}