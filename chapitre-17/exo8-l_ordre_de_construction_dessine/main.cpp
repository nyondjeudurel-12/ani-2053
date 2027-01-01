#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

// Représente un module du dépôt.
struct Module
{
    string nom;
    vector<int> dependances;
    vector<int> dependants;

    int hauteur = 0;
    int meilleurParent = -1;

    int restantes = 0;
    bool construit = false;
};

int main()
{
    int n;

    if (!(cin >> n))
        return 0;

    vector<Module> modules(n);
    map<string, int> indices;

    vector<vector<string>> nomsDependances(n);

    // Lecture des modules et de leurs dépendances.
    for (int i = 0; i < n; ++i)
    {
        int k;

        cin >> modules[i].nom >> k;

        indices[modules[i].nom] = i;

        for (int j = 0; j < k; ++j)
        {
            string nom;
            cin >> nom;

            nomsDependances[i].push_back(nom);
        }
    }

    int externes = 0;

    // Construction du graphe à partir des noms.
    for (int i = 0; i < n; ++i)
    {
        for (const string& nom : nomsDependances[i])
        {
            auto it = indices.find(nom);

            if (it == indices.end())
            {
                externes++;
                continue;
            }

            int dependance = it->second;

            modules[i].dependances.push_back(dependance);
            modules[dependance].dependants.push_back(i);
        }
    }

    // Les socles sont les modules sans dépendance interne.
    vector<string> socles;

    // Les sommets sont les modules dont personne ne dépend.
    vector<string> sommets;

    for (const Module& module : modules)
    {
        if (module.dependances.empty())
            socles.push_back(module.nom);

        if (module.dependants.empty())
            sommets.push_back(module.nom);
    }

    sort(socles.begin(), socles.end());
    sort(sommets.begin(), sommets.end());

    // Initialisation des modules prêts à construire.
    set<pair<string, int>> prets;

    for (int i = 0; i < n; ++i)
    {
        modules[i].restantes =
            static_cast<int>(modules[i].dependances.size());

        if (modules[i].restantes == 0)
        {
            prets.insert({modules[i].nom, i});
            modules[i].hauteur = 1;
        }
    }

    vector<int> ordre;

    // Construction dans l'ordre alphabétique des modules prêts.
    while (!prets.empty())
    {
        int courant = prets.begin()->second;

        prets.erase(prets.begin());

        modules[courant].construit = true;

        ordre.push_back(courant);

        // Met à jour les modules qui dépendent du module construit.
        for (int suivant : modules[courant].dependants)
        {
            // Calcul de la hauteur de la chaîne.
            int nouvelleHauteur = modules[courant].hauteur + 1;

            if (nouvelleHauteur > modules[suivant].hauteur)
            {
                modules[suivant].hauteur = nouvelleHauteur;
                modules[suivant].meilleurParent = courant;
            }
            else if (nouvelleHauteur == modules[suivant].hauteur)
            {
                int ancienParent = modules[suivant].meilleurParent;

                if (ancienParent == -1 ||
                    modules[courant].nom < modules[ancienParent].nom)
                {
                    modules[suivant].meilleurParent = courant;
                }
            }

            modules[suivant].restantes--;

            if (modules[suivant].restantes == 0)
            {
                prets.insert({modules[suivant].nom, suivant});
            }
        }
    }

    // Identification des modules bloqués.
    vector<string> bloques;

    for (const Module& module : modules)
    {
        if (!module.construit)
            bloques.push_back(module.nom);
    }

    sort(bloques.begin(), bloques.end());

    // Affichage de l'ordre de construction.
    cout << "ORDRE";

    if (ordre.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (int indice : ordre)
            cout << " " << modules[indice].nom;
    }

    cout << '\n';

    // Calcul et affichage de la chaîne la plus longue.
    if (n == 0)
    {
        cout << "CHAINE 0\n";
    }
    else if (!bloques.empty())
    {
        cout << "CHAINE INDEFINIE\n";
    }
    else
    {
        int sommet = 0;

        // Recherche du module ayant la plus grande hauteur.
        for (int i = 1; i < n; ++i)
        {
            if (modules[i].hauteur > modules[sommet].hauteur)
            {
                sommet = i;
            }
            else if (modules[i].hauteur == modules[sommet].hauteur &&
                     modules[i].nom < modules[sommet].nom)
            {
                sommet = i;
            }
        }

        // Remonte vers la dépendance la plus haute.
        vector<int> chaine;

        int courant = sommet;

        while (courant != -1)
        {
            chaine.push_back(courant);
            courant = modules[courant].meilleurParent;
        }

        // Affichage de la chaîne du bas vers le haut.
        reverse(chaine.begin(), chaine.end());

        cout << "CHAINE " << chaine.size();

        for (int indice : chaine)
            cout << (indice == chaine.front() ? " " : ">")
                 << modules[indice].nom;

        cout << '\n';
    }

    // Affichage des socles.
    cout << "SOCLES";

    if (socles.empty())
        cout << " AUCUN";
    else
    {
        for (const string& nom : socles)
            cout << " " << nom;
    }

    cout << '\n';

    // Affichage des sommets.
    cout << "SOMMETS";

    if (sommets.empty())
        cout << " AUCUN";
    else
    {
        for (const string& nom : sommets)
            cout << " " << nom;
    }

    cout << '\n';

    cout << "EXTERNES " << externes << '\n';

    // Affichage des modules bloqués.
    cout << "BLOQUES";

    if (bloques.empty())
        cout << " AUCUN";
    else
    {
        for (const string& nom : bloques)
            cout << " " << nom;
    }

    cout << '\n';

    return 0;
}
