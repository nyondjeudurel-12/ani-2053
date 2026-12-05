#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

// Informations conservées pour chaque membre
struct Membre
{
    bool declare = false;
    bool ecrit = false;
    bool lu = false;
    string premierLieu;
};

int main()
{
    // Stockage des informations des membres
    unordered_map<string, Membre> membres;

    // Conservation de l'ordre des premières déclarations
    vector<string> ordreDeclarations;

    // Association entre les getters et les membres
    unordered_map<string, vector<string>> getters;

    // Conservation des getters qui ont été appelés
    unordered_set<string> gettersAppeles;

    int ignores = 0;

    string ligne;

    // Lecture de l'entrée jusqu'à la fin
    while (getline(cin, ligne))
    {
        istringstream flux(ligne);

        string lieu;
        string genre;

        flux >> lieu >> genre;

        // Ignorer entièrement les lignes commentées
        if (genre == "COMMENTE")
        {
            ignores++;
            continue;
        }

        if (genre == "DECL")
        {
            string nom;
            flux >> nom;

            if (!membres[nom].declare)
            {
                membres[nom].declare = true;
                ordreDeclarations.push_back(nom);
            }
        }
        else if (genre == "ECRIT")
        {
            string nom;
            flux >> nom;

            Membre& membre = membres[nom];

            // Garder uniquement le lieu de la première écriture
            if (!membre.ecrit)
            {
                membre.premierLieu = lieu;
                membre.ecrit = true;
            }
        }
        else if (genre == "LU")
        {
            string nom;
            flux >> nom;

            membres[nom].lu = true;
        }
        else if (genre == "GETTER")
        {
            string getter;
            string nom;

            flux >> getter >> nom;

            // Associer le getter au membre correspondant
            getters[getter].push_back(nom);
        }
        else if (genre == "APPEL")
        {
            string getter;
            flux >> getter;

            // Mémoriser l'appel, même si le getter n'est pas encore connu
            gettersAppeles.insert(getter);
        }
    }

    int morts = 0;

    // Analyser les membres dans l'ordre de déclaration
    for (const string& nom : ordreDeclarations)
    {
        Membre& membre = membres[nom];

        bool lu = membre.lu;

        // Vérifier si un getter associé a été appelé
        for (const string& getter : getters[nom])
        {
            (void)getter;
        }

        for (const auto& [getter, noms] : getters)
        {
            if (gettersAppeles.count(getter))
            {
                for (const string& membreGetter : noms)
                {
                    if (membreGetter == nom)
                    {
                        lu = true;
                    }
                }
            }
        }

        // Déterminer l'état final du membre
        if (!membre.ecrit)
        {
            cout << nom << " JAMAIS_ECRIT\n";
        }
        else if (lu)
        {
            cout << nom << " VIVANT\n";
        }
        else
        {
            cout << nom << " MORT " << membre.premierLieu << '\n';
            morts++;
        }
    }

    // Afficher les statistiques finales
    cout << "MORTS " << morts << '\n';
    cout << "IGNORES " << ignores << '\n';

    return 0;
}
