#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

// Informations conservées pour chaque piège.
struct Piege
{
    set<string> applications;
    int commentaires = 0;

    bool correctionExiste = false;
    string endroit;
    long long appelants = 0;
};

// Informations concernant une correction possible.
struct Correction
{
    string etiquette;
    string endroit;
    long long appelants;
};

int main()
{
    int n;
    cin >> n;

    // Associe chaque étiquette à ses informations.
    map<string, Piege> pieges;

    // Conserve l'ordre de première apparition des étiquettes.
    vector<string> ordre;

    // Lecture des commentaires d'avertissement.
    for (int i = 0; i < n; i++)
    {
        string application;
        string lieu;
        string etiquette;

        cin >> application >> lieu >> etiquette;

        // Enregistre une nouvelle étiquette si nécessaire.
        if (pieges.find(etiquette) == pieges.end())
        {
            ordre.push_back(etiquette);
        }

        Piege& piege = pieges[etiquette];

        // Compte les commentaires.
        piege.commentaires++;

        // Le set évite de compter deux fois la même application.
        piege.applications.insert(application);
    }

    int m;
    cin >> m;

    // Lecture des corrections proposées.
    for (int i = 0; i < m; i++)
    {
        string etiquette;
        string endroit;
        long long appelants;

        cin >> etiquette >> endroit >> appelants;

        // Ignore les corrections pour les étiquettes inconnues.
        auto it = pieges.find(etiquette);

        if (it == pieges.end())
        {
            continue;
        }

        Piege& piege = it->second;

        // Une correction ne concerne que les pièges partagés.
        if (piege.applications.size() < 2)
        {
            continue;
        }

        // Garde la correction qui casse le moins d'appelants.
        // En cas d'égalité, la première correction est conservée.
        if (!piege.correctionExiste ||
            appelants < piege.appelants)
        {
            piege.correctionExiste = true;
            piege.endroit = endroit;
            piege.appelants = appelants;
        }
    }

    int bibliotheques = 0;
    int locaux = 0;

    long long commentairesEvites = 0;
    long long casseTotal = 0;

    // Affiche les résultats dans l'ordre demandé.
    for (const string& etiquette : ordre)
    {
        const Piege& piege = pieges[etiquette];

        if (piege.applications.size() >= 2)
        {
            bibliotheques++;

            commentairesEvites += piege.commentaires;

            cout << etiquette << " BIBLIOTHEQUE "
                 << piege.applications.size();

            if (piege.correctionExiste)
            {
                cout << " CORRIGER " << piege.endroit
                     << " CASSE " << piege.appelants;

                casseTotal += piege.appelants;
            }
            else
            {
                cout << " CORRIGER AUCUN";
            }

            cout << '\n';
        }
        else
        {
            locaux++;

            cout << etiquette << " LOCAL "
                 << piege.applications.size() << '\n';
        }
    }

    // Affiche les quatre statistiques finales.
    cout << "BIBLIOTHEQUE " << bibliotheques << '\n';
    cout << "LOCAUX " << locaux << '\n';
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}
