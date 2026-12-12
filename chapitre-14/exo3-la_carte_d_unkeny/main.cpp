#include <iostream>
#include <string>
#include <map>

using namespace std;

int main()
{
    // Associe chaque dossier à son nombre de fichiers.
    // map trie automatiquement les clés par ordre alphabétique ASCII.
    map<string, int> dossiers;

    int racine = 0;
    int fichiers = 0;

    string chemin;

    // Lit les chemins jusqu'à la fin de l'entrée.
    while (cin >> chemin)
    {
        fichiers++;

        // Recherche le premier séparateur.
        size_t position = chemin.find('/');

        // Un fichier sans séparateur appartient à la racine.
        if (position == string::npos)
        {
            racine++;
        }
        else
        {
            // Récupère uniquement le premier dossier.
            string dossier = chemin.substr(0, position);

            dossiers[dossier]++;
        }
    }

    // Affiche les dossiers dans l'ordre alphabétique.
    for (const auto& dossier : dossiers)
    {
        cout << dossier.first << " " << dossier.second << '\n';
    }

    // Recherche le dossier qui contient le plus de fichiers.
    string deborde = "AUCUN";

    if (dossiers.size() >= 2)
    {
        int maximum = 0;
        int deuxiemeMaximum = 0;
        string nomMaximum;

        for (const auto& dossier : dossiers)
        {
            int nombre = dossier.second;

            if (nombre > maximum)
            {
                deuxiemeMaximum = maximum;
                maximum = nombre;
                nomMaximum = dossier.first;
            }
            else if (nombre > deuxiemeMaximum)
            {
                deuxiemeMaximum = nombre;
            }
        }

        // Le débordement exige au moins 6 fichiers
        // et au moins trois fois plus que chaque autre dossier.
        if (maximum >= 6 && maximum >= 3 * deuxiemeMaximum)
        {
            deborde = nomMaximum;
        }
    }

    // Affiche les statistiques finales.
    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';
    cout << "DEBORDE " << deborde << '\n';

    return 0;
}
