#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    // Initialisation des compteurs.
    int format = 0;
    int exportateur = 0;
    int chargeur = 0;
    int inexpliques = 0;
    int aVerifier = 0;
    int totalQuestions = 0;
    int chargeurHorsDeCause = 0;

    for (int i = 0; i < n; i++)
    {
        string propriete;
        string r1, r2, r3;

        // Lecture des trois réponses.
        cin >> propriete >> r1 >> r2 >> r3;

        string cause;
        string action;
        int questions = 0;

        // Première question : le format prévoit-il la propriété ?
        questions++;

        if (r1 == "NON")
        {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
            format++;
            chargeurHorsDeCause++;
        }
        else if (r1 == "?")
        {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
            aVerifier++;
        }
        else
        {
            // Deuxième question : l'exportateur l'a-t-il écrite ?
            questions++;

            if (r2 == "NON")
            {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                exportateur++;
                chargeurHorsDeCause++;
            }
            else if (r2 == "?")
            {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                aVerifier++;
            }
            else
            {
                // Troisième question : le chargeur la lit-il ?
                questions++;

                if (r3 == "NON")
                {
                    cause = "CHARGEUR";
                    action = "CORRIGER_LE_CHARGEUR";
                    chargeur++;
                }
                else if (r3 == "?")
                {
                    cause = "A_VERIFIER";
                    action = "LIRE_LE_CHARGEUR";
                    aVerifier++;
                }
                else
                {
                    cause = "INEXPLIQUE";
                    action = "CHERCHER_AILLEURS";
                    inexpliques++;
                }
            }
        }

        // Addition du nombre de questions posées.
        totalQuestions += questions;

        // Affichage du résultat pour cette propriété.
        cout << propriete << " "
             << cause << " "
             << action << " "
             << questions << "\n";
    }

    // Affichage des sept statistiques finales.
    cout << "FORMAT " << format << "\n";
    cout << "EXPORTATEUR " << exportateur << "\n";
    cout << "CHARGEUR " << chargeur << "\n";
    cout << "INEXPLIQUE " << inexpliques << "\n";
    cout << "A_VERIFIER " << aVerifier << "\n";
    cout << "QUESTIONS " << totalQuestions << "\n";
    cout << "CHARGEUR_HORS_DE_CAUSE "
         << chargeurHorsDeCause << "\n";

    return 0;
}