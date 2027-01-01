#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <deque>
#include <set>

using namespace std;

// Un état associe chaque élément à sa ressource.
using Etat = map<string, string>;

// Historique borné des instantanés.
class Historique
{
private:
    int profondeur;
    Etat etat;
    deque<Etat> annulations;
    deque<Etat> retablissements;

    // Ressources rencontrées et ressources déjà libérées.
    set<string> vues;
    set<string> liberees;

    bool gesteActif = false;
    int dernierGeste = -1;

    // Ajoute un instantané en respectant la profondeur maximale.
    void EmpilerAnnulation()
    {
        annulations.push_back(etat);

        if (static_cast<int>(annulations.size()) > profondeur)
        {
            annulations.pop_front();
        }
    }

    // Recherche les ressources encore citées dans tous les états.
    set<string> RessourcesVivantes() const
    {
        set<string> vivantes;

        // État actuellement affiché.
        for (const auto& element : etat)
        {
            vivantes.insert(element.second);
        }

        // Instantanés de la pile d'annulation.
        for (const Etat& instantane : annulations)
        {
            for (const auto& element : instantane)
            {
                vivantes.insert(element.second);
            }
        }

        // Instantanés de la pile de rétablissement.
        for (const Etat& instantane : retablissements)
        {
            for (const auto& element : instantane)
            {
                vivantes.insert(element.second);
            }
        }

        return vivantes;
    }

    // Libère les ressources qui ne sont plus citées.
    void VerifierLiberations()
    {
        set<string> vivantes = RessourcesVivantes();

        // Le set garantit l'ordre ASCII des libérations.
        for (const string& ressource : vues)
        {
            if (vivantes.find(ressource) == vivantes.end() &&
                liberees.find(ressource) == liberees.end())
            {
                cout << "LIBERE " << ressource << '\n';
                liberees.insert(ressource);
            }
        }
    }

    // Termine le geste de glissement en cours.
    void CouperGeste()
    {
        gesteActif = false;
        dernierGeste = -1;
    }

public:
    explicit Historique(int p)
        : profondeur(p)
    {
    }

    // Ajoute un élément s'il n'existe pas déjà.
    void Ajouter(const string& element, const string& ressource)
    {
        CouperGeste();

        if (etat.find(element) == etat.end())
        {
            EmpilerAnnulation();
            retablissements.clear();

            etat[element] = ressource;
            vues.insert(ressource);
        }

        VerifierLiberations();
    }

    // Supprime un élément présent.
    void Supprimer(const string& element)
    {
        CouperGeste();

        auto it = etat.find(element);

        if (it != etat.end())
        {
            EmpilerAnnulation();
            retablissements.clear();

            etat.erase(it);
        }

        VerifierLiberations();
    }

    // Enregistre un glissement accepté.
    void Glisser(const string& element, int geste)
    {
        auto it = etat.find(element);

        if (it == etat.end())
        {
            // Une commande ignorée coupe le geste précédent.
            CouperGeste();
            VerifierLiberations();
            return;
        }

        // Plusieurs pas consécutifs du même geste ne créent
        // qu'un seul instantané.
        if (!gesteActif || dernierGeste != geste)
        {
            EmpilerAnnulation();
            retablissements.clear();
        }

        gesteActif = true;
        dernierGeste = geste;

        VerifierLiberations();
    }

    // Annule la dernière modification.
    void Annuler()
    {
        CouperGeste();

        if (!annulations.empty())
        {
            retablissements.push_back(etat);
            etat = annulations.back();
            annulations.pop_back();
        }

        VerifierLiberations();
    }

    // Rétablit la modification précédemment annulée.
    void Retablir()
    {
        CouperGeste();

        if (!retablissements.empty())
        {
            annulations.push_back(etat);

            if (static_cast<int>(annulations.size()) > profondeur)
            {
                annulations.pop_front();
            }

            etat = retablissements.back();
            retablissements.pop_back();
        }

        VerifierLiberations();
    }

    // Affiche les cinq statistiques finales.
    void AfficherBilan() const
    {
        set<string> vivantes = RessourcesVivantes();

        cout << "ELEMENTS " << etat.size() << '\n';
        cout << "ANNULABLES " << annulations.size() << '\n';
        cout << "REFAISABLES " << retablissements.size() << '\n';
        cout << "VIVANTES " << vivantes.size() << '\n';
        cout << "LIBEREES " << liberees.size() << '\n';
    }
};

int main()
{
    int profondeur;

    if (!(cin >> profondeur))
    {
        return 0;
    }

    Historique historique(profondeur);

    string ligne;

    // Ignore la fin de la première ligne.
    getline(cin, ligne);

    // Traite les commandes jusqu'à la fin de l'entrée.
    while (getline(cin, ligne))
    {
        istringstream flux(ligne);

        string commande;

        if (!(flux >> commande))
        {
            continue;
        }

        if (commande == "AJOUTE")
        {
            string element;
            string ressource;

            if (flux >> element >> ressource)
            {
                historique.Ajouter(element, ressource);
            }
        }
        else if (commande == "SUPPRIME")
        {
            string element;

            if (flux >> element)
            {
                historique.Supprimer(element);
            }
        }
        else if (commande == "GLISSE")
        {
            string element;
            int geste;

            if (flux >> element >> geste)
            {
                historique.Glisser(element, geste);
            }
        }
        else if (commande == "ANNULE")
        {
            historique.Annuler();
        }
        else if (commande == "REFAIT")
        {
            historique.Retablir();
        }
    }

    historique.AfficherBilan();

    return 0;
}
