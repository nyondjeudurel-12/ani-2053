#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

int main()
{
    // Stocke les membres et conserve leur ordre d'apparition.
    vector<string> membres;
    set<string> membresVus;

    // Stocke les méthodes dans leur ordre de première apparition.
    vector<string> methodes;
    set<string> methodesVues;
    set<string> methodesPubliques;

    // Stocke les fichiers appelants sans doublons.
    set<string> appelants;
    set<string> applications;

    long long corpsEvites = 0;
    bool appeleParMoteur = false;

    string ligne;

    // Lit toutes les lignes jusqu'à la fin de l'entrée.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        istringstream flux(ligne);

        string genre;
        flux >> genre;

        if (genre == "MEMBRE")
        {
            string nom;
            flux >> nom;

            // Ajoute uniquement les membres différents.
            if (membresVus.insert(nom).second)
            {
                membres.push_back(nom);
            }
        }
        else if (genre == "METHODE")
        {
            string nom;
            string acces;

            flux >> nom >> acces;

            // Conserve l'ordre de première apparition des méthodes.
            if (methodesVues.insert(nom).second)
            {
                methodes.push_back(nom);
            }

            // Une méthode est promise si elle est publique
            // au moins une fois.
            if (acces == "PUBLIQUE")
            {
                methodesPubliques.insert(nom);
            }
        }
        else if (genre == "CORPS")
        {
            string nom;
            long long lignes;

            flux >> nom >> lignes;

            // Additionne les corps, même ceux des méthodes privées.
            corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            string chemin;
            flux >> chemin;

            // Un même fichier appelant ne compte qu'une fois.
            appelants.insert(chemin);

            if (chemin.rfind("Engine/", 0) == 0 ||
                chemin.rfind("Kernel/", 0) == 0)
            {
                appeleParMoteur = true;
            }
            else if (chemin.rfind("Applications/", 0) == 0)
            {
                // Récupère le nom de l'application.
                size_t debut = string("Applications/").size();
                size_t fin = chemin.find('/', debut);

                string application = chemin.substr(
                    debut,
                    fin - debut
                );

                applications.insert(application);
            }
        }
    }

    // Affiche les membres possédés.
    cout << "POSSEDE " << membres.size();

    for (const string& nom : membres)
    {
        cout << " " << nom;
    }

    cout << '\n';

    // Détermine qui appelle la classe.
    cout << "APPELE_PAR ";

    if (appelants.empty())
    {
        cout << "PERSONNE";
    }
    else if (appeleParMoteur)
    {
        cout << "MOTEUR";
    }
    else if (applications.size() == 1)
    {
        cout << "UNE_APPLICATION " << *applications.begin();
    }
    else
    {
        cout << "APPLICATIONS " << applications.size();
    }

    cout << '\n';

    // Affiche le nombre de fichiers appelants différents.
    cout << "APPELANTS " << appelants.size() << '\n';

    // Affiche uniquement les méthodes publiques différentes.
    // Leur ordre correspond à leur première apparition.
    int nombrePromesses = 0;

    for (const string& nom : methodes)
    {
        if (methodesPubliques.count(nom) > 0)
        {
            nombrePromesses++;
        }
    }

    cout << "PROMET " << nombrePromesses;

    for (const string& nom : methodes)
    {
        if (methodesPubliques.count(nom) > 0)
        {
            cout << " " << nom;
        }
    }

    cout << '\n';

    // Affiche le total des lignes de corps évitées.
    cout << "CORPS_EVITES " << corpsEvites << '\n';

    // La simplicité dépend uniquement du nombre de membres.
    cout << "VERDICT ";

    if (membres.size() <= 3)
    {
        cout << "SIMPLE";
    }
    else
    {
        cout << "RICHE";
    }

    cout << '\n';

    return 0;
}