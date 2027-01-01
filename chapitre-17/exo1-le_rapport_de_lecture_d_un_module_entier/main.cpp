#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <array>
#include <unordered_set>

using namespace std;

// Associe chaque rubrique à son indice.
int getRubrique(const string& nom)
{
    const array<string, 5> rubriques = {
        "FAIT", "POSSEDE", "ENTREES", "PIEGES", "DETTES"
    };

    for (int i = 0; i < 5; ++i)
    {
        if (rubriques[i] == nom)
            return i;
    }

    return -1;
}

// Informations concernant une affirmation.
struct Affirmation
{
    string rubrique;
    string id;
    string nature;
    string preuve;
    bool verifiee;
};

int main()
{
    const array<string, 5> rubriques = {
        "FAIT", "POSSEDE", "ENTREES", "PIEGES", "DETTES"
    };

    vector<Affirmation> affirmations;
    unordered_set<string> listeAuteur;

    array<bool, 5> rubriqueQuestionnee = {false, false, false, false, false};
    array<int, 5> compteurs = {0, 0, 0, 0, 0};

    int questions = 0;
    string ligne;

    // Lecture de toutes les lignes, jusqu'à la fin de l'entrée.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        istringstream flux(ligne);

        string commande;
        flux >> commande;

        if (commande == "AFFIRMATION")
        {
            Affirmation a;

            flux >> a.rubrique >> a.id >> a.nature >> a.preuve;

            int index = getRubrique(a.rubrique);

            if (index == -1)
                continue;

            // Une mesure vérifie toujours une affirmation.
            // Une phrase lue dans le code est également vérifiée.
            a.verifiee = (
                a.preuve == "MESURE" ||
                (a.preuve == "LU" && a.nature == "PHRASE")
            );

            affirmations.push_back(a);
            compteurs[index]++;
        }
        else if (commande == "LISTE")
        {
            string id;
            flux >> id;

            listeAuteur.insert(id);
        }
        else if (commande == "QUESTION")
        {
            string rubrique;
            flux >> rubrique;

            int index = getRubrique(rubrique);

            if (index != -1)
            {
                questions++;
                rubriqueQuestionnee[index] = true;
            }
        }
    }

    vector<string> nonVerifiees;
    vector<string> oubliees;

    int verifiees = 0;

    // Analyse des affirmations dans leur ordre d'entrée.
    for (const Affirmation& a : affirmations)
    {
        if (a.verifiee)
        {
            verifiees++;
        }
        else
        {
            nonVerifiees.push_back(a.id);

            // Une affirmation non vérifiée non déclarée
            // dans la liste de l'auteur constitue un oubli.
            if (listeAuteur.find(a.id) == listeAuteur.end())
            {
                oubliees.push_back(a.id);
            }
        }
    }

    // Affichage des cinq rubriques.
    for (int i = 0; i < 5; ++i)
    {
        cout << rubriques[i] << " " << compteurs[i] << '\n';
    }

    cout << "VERIFIEES " << verifiees << '\n';

    // Affichage des affirmations non vérifiées.
    cout << "NON_VERIFIEES " << nonVerifiees.size();

    for (const string& id : nonVerifiees)
        cout << " " << id;

    cout << '\n';

    // Affichage des affirmations oubliées.
    cout << "OUBLIEES " << oubliees.size();

    for (const string& id : oubliees)
        cout << " " << id;

    cout << '\n';

    cout << "QUESTIONS " << questions << '\n';

    // Affichage des rubriques à reprendre dans l'ordre fixe.
    cout << "A_REPRENDRE";

    bool aucune = true;

    for (int i = 0; i < 5; ++i)
    {
        if (rubriqueQuestionnee[i])
        {
            cout << " " << rubriques[i];
            aucune = false;
        }
    }

    if (aucune)
        cout << " AUCUNE";

    cout << '\n';

    // Détermination du verdict selon les priorités imposées.
    string verdict;

    bool incomplet = false;

    for (int i = 0; i < 5; ++i)
    {
        if (compteurs[i] == 0)
            incomplet = true;
    }

    if (incomplet)
        verdict = "INCOMPLET";
    else if (!oubliees.empty())
        verdict = "OUBLIS";
    else if (questions > 0)
        verdict = "A_CORRIGER";
    else
        verdict = "UTILISABLE";

    cout << "VERDICT " << verdict << '\n';

    return 0;
}
