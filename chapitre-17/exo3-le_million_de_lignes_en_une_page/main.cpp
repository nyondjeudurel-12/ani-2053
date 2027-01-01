#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

// Représente un module du dépôt.
struct Module
{
    string nom;
    int couche;
    long long lignes;
};

// Représente une dépendance entre deux modules.
struct Dependance
{
    string source;
    string cible;
};

// Retourne l'indice correspondant à une couche.
int obtenirCouche(const string& nom)
{
    const array<string, 5> couches = {
        "FONDATION",
        "SYSTEME",
        "EXECUTION",
        "MOTEUR",
        "APPLICATION"
    };

    for (int i = 0; i < 5; ++i)
    {
        if (couches[i] == nom)
            return i;
    }

    return -1;
}

// Recherche un module par son nom.
int trouverModule(const vector<Module>& modules, const string& nom)
{
    for (int i = 0; i < static_cast<int>(modules.size()); ++i)
    {
        if (modules[i].nom == nom)
            return i;
    }

    return -1;
}

int main()
{
    const array<string, 5> nomsCouches = {
        "FONDATION",
        "SYSTEME",
        "EXECUTION",
        "MOTEUR",
        "APPLICATION"
    };

    int n = 0;
    int k = 0;

    if (!(cin >> n >> k))
        return 0;

    vector<Module> modules;

    array<int, 5> nombreModules = {0, 0, 0, 0, 0};
    array<long long, 5> lignesCouches = {0, 0, 0, 0, 0};

    long long totalLignes = 0;

    // Lecture des modules et calcul des statistiques par couche.
    for (int i = 0; i < n; ++i)
    {
        Module module;
        string nomCouche;

        cin >> module.nom >> nomCouche >> module.lignes;

        module.couche = obtenirCouche(nomCouche);

        modules.push_back(module);

        if (module.couche >= 0)
        {
            nombreModules[module.couche]++;
            lignesCouches[module.couche] += module.lignes;
            totalLignes += module.lignes;
        }
    }

    int m = 0;
    cin >> m;

    vector<Dependance> dependances;

    // Lecture des dépendances dans leur ordre d'entrée.
    for (int i = 0; i < m; ++i)
    {
        Dependance dependance;

        cin >> dependance.source >> dependance.cible;

        dependances.push_back(dependance);
    }

    // Affichage des statistiques des cinq couches.
    for (int i = 0; i < 5; ++i)
    {
        cout << nomsCouches[i] << " "
             << nombreModules[i] << " "
             << lignesCouches[i] << '\n';
    }

    cout << "TOTAL " << modules.size()
         << " " << totalLignes << '\n';

    // Tri des modules par nombre de lignes décroissant,
    // puis par nom dans l'ordre ASCII croissant.
    vector<Module> tries = modules;

    sort(tries.begin(), tries.end(),
        [](const Module& a, const Module& b)
        {
            if (a.lignes != b.lignes)
                return a.lignes > b.lignes;

            return a.nom < b.nom;
        });

    int nombreMontres = min(k, static_cast<int>(tries.size()));

    long long lignesMontrees = 0;

    cout << "PLUS_GROS";

    if (nombreMontres == 0)
    {
        cout << " AUCUN";
    }
    else
    {
        for (int i = 0; i < nombreMontres; ++i)
        {
            cout << " " << tries[i].nom;
            lignesMontrees += tries[i].lignes;
        }
    }

    cout << '\n';

    // Calcul de la part entière des lignes représentées.
    long long part = 0;

    if (totalLignes > 0)
    {
        part = (lignesMontrees * 100) / totalLignes;
    }

    cout << "PART " << part << '\n';

    // Recherche des dépendances à rebours et hors carte.
    vector<string> aRebours;
    int horsCarte = 0;

    for (const Dependance& dependance : dependances)
    {
        int indiceSource = trouverModule(modules, dependance.source);
        int indiceCible = trouverModule(modules, dependance.cible);

        // Une dépendance avec un module absent est hors carte.
        if (indiceSource == -1 || indiceCible == -1)
        {
            horsCarte++;
            continue;
        }

        // Une dépendance est à rebours si la source
        // appartient à une couche inférieure à la cible.
        if (modules[indiceSource].couche <
            modules[indiceCible].couche)
        {
            aRebours.push_back(
                dependance.source + ">" + dependance.cible
            );
        }
    }

    cout << "A_REBOURS " << aRebours.size();

    for (const string& dependance : aRebours)
    {
        cout << " " << dependance;
    }

    cout << '\n';

    cout << "HORS_CARTE " << horsCarte << '\n';

    return 0;
}
