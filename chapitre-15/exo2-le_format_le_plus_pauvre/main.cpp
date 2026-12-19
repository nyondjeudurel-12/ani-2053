#include <iostream>
#include <string>
#include <sstream>
#include <cstdint>

using namespace std;

int main()
{
    string ligne;

    // Compteurs des fichiers traités.
    uint64_t binaires = 0;
    uint64_t textes = 0;
    uint64_t sommets = 0;

    // Lecture de chaque ligne jusqu'à la fin de l'entrée.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        istringstream flux(ligne);
        string commande;

        flux >> commande;

        if (commande == "FICHIER")
        {
            string nom;
            uint64_t taille, triangles;

            flux >> nom >> taille >> triangles;

            // Vérifie si la taille correspond à un STL binaire.
            uint64_t tailleAttendue = 84ULL + 50ULL * triangles;

            if (taille >= 84 && taille == tailleAttendue)
            {
                uint64_t nombreSommets = 3ULL * triangles;

                cout << nom << " BINAIRE "
                     << triangles << " TRIANGLES "
                     << nombreSommets << " SOMMETS\n";

                binaires++;
                sommets += nombreSommets;
            }
            else
            {
                cout << nom << " TEXTE\n";
                textes++;
            }
        }
        else if (commande == "EXPORT")
        {
            string nom;
            uint64_t triangles;

            flux >> nom >> triangles;

            // Calcule la taille du STL binaire.
            uint64_t taille = 84ULL + 50ULL * triangles;

            cout << nom << " TAILLE " << taille << "\n";
        }
        else if (commande == "SOURCE")
        {
            string propriete;

            string garde = "";
            string perdu = "";

            // Classe chaque propriété dans la bonne liste.
            while (flux >> propriete)
            {
                if (propriete == "POSITION" ||
                    propriete == "NORMALE")
                {
                    if (!garde.empty())
                        garde += " ";

                    garde += propriete;
                }
                else
                {
                    if (!perdu.empty())
                        perdu += " ";

                    perdu += propriete;
                }
            }

            // Affiche les propriétés conservées.
            cout << "GARDE ";

            if (garde.empty())
                cout << "AUCUNE";
            else
                cout << garde;

            cout << "\n";

            // Affiche les propriétés perdues.
            cout << "PERDU ";

            if (perdu.empty())
                cout << "AUCUNE";
            else
                cout << perdu;

            cout << "\n";
        }
    }

    // Affichage des trois totaux.
    cout << "BINAIRES " << binaires << "\n";
    cout << "TEXTES " << textes << "\n";
    cout << "SOMMETS " << sommets << "\n";

    return 0;
}