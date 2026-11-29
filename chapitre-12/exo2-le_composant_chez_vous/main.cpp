#include <iostream>
#include <string>

using namespace std;

int main()
{
    // Lire l'intervalle et le chemin du document.
    string commande;
    int intervalle;
    string document;

    cin >> commande >> intervalle;
    cin >> commande >> document;

    // Construire le nom du fichier de secours.
    string secoursNom;

    if (document == "-")
    {
        secoursNom = "planche-sans-nom.nkref.auto";
    }
    else
    {
        secoursNom = document + ".auto";
    }

    // Initialiser l'état du composant.
    int tempsEcoule = 0;
    int instant = 0;

    bool change = false;
    bool disqueOK = true;

    // Initialiser les compteurs.
    int sauvegardes = 0;
    int echecs = 0;

    // Lire et traiter les commandes jusqu'à la fin de l'entrée.
    while (cin >> commande)
    {
        if (commande == "TOUCH")
        {
            // La planche vient d'être modifiée.
            change = true;
        }
        else if (commande == "TICK")
        {
            int duree;
            cin >> duree;

            // Ajouter uniquement les durées positives.
            if (duree > 0)
            {
                tempsEcoule += duree;
                instant += duree;
            }

            // Vérifier si une sauvegarde automatique est nécessaire.
            if (change && tempsEcoule >= intervalle)
            {
                if (disqueOK)
                {
                    // Écriture réussie : sauvegarder et réinitialiser.
                    cout << instant << " SECOURS\n";

                    sauvegardes++;

                    change = false;
                    tempsEcoule = 0;
                }
                else
                {
                    // Écriture échouée : conserver l'état actuel.
                    cout << instant << " ECHEC\n";

                    echecs++;
                }
            }
        }
        else if (commande == "CTRL_S")
        {
            // L'artiste demande une sauvegarde manuelle.
            if (disqueOK)
            {
                cout << instant << " MANUELLE\n";

                // Une sauvegarde manuelle réussie réinitialise le composant.
                change = false;
                tempsEcoule = 0;
            }
            else
            {
                cout << instant << " MANUELLE_ECHEC\n";

                echecs++;
            }
        }
        else if (commande == "DISQUE")
        {
            string etat;
            cin >> etat;

            // Modifier l'état du disque.
            if (etat == "PLEIN")
            {
                disqueOK = false;
            }
            else if (etat == "OK")
            {
                disqueOK = true;
            }
        }
    }

    // Afficher les statistiques finales.
    cout << "SAUVEGARDES " << sauvegardes << "\n";
    cout << "ECHECS " << echecs << "\n";

    cout << "EN_ATTENTE ";

    if (change)
    {
        cout << "OUI\n";
    }
    else
    {
        cout << "NON\n";
    }

    cout << "SECOURS_NOM " << secoursNom << "\n";

    return 0;
}