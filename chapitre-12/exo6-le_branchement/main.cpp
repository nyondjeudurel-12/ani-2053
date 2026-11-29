#include <iostream>
#include <string>
#include <vector>

// Représente un événement reçu en entrée.
struct Evenement
{
    long long seconde;
    std::string type;
};

// Représente une écriture effectuée dans un fichier.
struct Ecriture
{
    long long seconde;
    std::string type;
    std::string chemin;
    int changements;
};

int main()
{
    std::string mode;
    std::string mot;
    std::string document;

    int intervalle;

    // Lecture du mode.
    std::cin >> mot >> mode;

    // Lecture de l'intervalle.
    std::cin >> mot >> intervalle;

    // Lecture du chemin du document original.
    std::cin >> mot >> document;

    // Le chemin courant commence par le document original.
    std::string cheminCourant = document;

    // État initial de la planche.
    int changements = 0;
    int documentSauve = 0;
    int E = 0;

    bool change = false;
    bool etoile = false;

    // Stockage des événements et des écritures.
    std::vector<Evenement> evenements;
    std::vector<Ecriture> ecritures;

    // Lecture des événements.
    long long seconde;
    std::string type;

    while (std::cin >> seconde >> type)
    {
        evenements.push_back({seconde, type});
    }

    // Fonction qui simule une écriture dans un fichier.
    auto enregistrer = [&](long long s, const std::string& typeEcriture,
                           const std::string& chemin)
    {
        ecritures.push_back({s, typeEcriture, chemin, changements});

        // Seul le fichier original met à jour le document de départ.
        if (chemin == document)
        {
            documentSauve = changements;
        }
    };

    long long temps = 0;
    std::size_t i = 0;
    bool termine = false;

    // Simulation des secondes et des événements.
    while (i < evenements.size() && !termine)
    {
        long long prochaineSeconde = evenements[i].seconde;

        // Les secondes sans événement doivent quand même faire avancer le Tick.
        while (temps < prochaineSeconde)
        {
            if (temps >= 1)
            {
                E++;

                // Déclenchement du secours si le délai est atteint.
                if (change && E >= intervalle)
                {
                    std::string cheminSecours = cheminCourant + ".auto";

                    enregistrer(temps, "AUTO", cheminSecours);

                    // Le secours remet le compteur et l'état de changement à zéro.
                    change = false;
                    E = 0;

                    // En mode NAIF, le chemin courant change et l'étoile s'éteint.
                    if (mode == "NAIF")
                    {
                        cheminCourant = cheminSecours;
                        etoile = false;
                    }
                }
            }

            temps++;
        }

        // Tous les événements de la seconde courante sont traités avant le Tick.
        while (i < evenements.size()
               && evenements[i].seconde == temps)
        {
            const std::string& evenement = evenements[i].type;

            // FIN arrête immédiatement la simulation.
            if (evenement == "FIN")
            {
                termine = true;
                break;
            }

            // Une modification de la planche.
            if (evenement == "CHANGE")
            {
                changements++;
                change = true;
                etoile = true;
            }

            // Enregistrement manuel par l'artiste.
            else if (evenement == "CTRL_S")
            {
                enregistrer(temps, "MANUEL", cheminCourant);

                etoile = false;
                change = false;
                E = 0;
            }

            i++;
        }

        // FIN ne doit jamais déclencher le Tick de sa seconde.
        if (termine)
        {
            break;
        }

        // Tick de la seconde courante.
        if (temps >= 1)
        {
            E++;

            if (change && E >= intervalle)
            {
                std::string cheminSecours = cheminCourant + ".auto";

                enregistrer(temps, "AUTO", cheminSecours);

                change = false;
                E = 0;

                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }
            }
        }

        temps++;
    }

    // Affichage de toutes les écritures dans leur ordre.
    for (const Ecriture& e : ecritures)
    {
        std::cout << e.seconde << " "
                  << e.type << " "
                  << e.chemin << " "
                  << e.changements << "\n";
    }

    // Affichage de l'état final.
    long long fin = 0;

    for (const Evenement& e : evenements)
    {
        if (e.type == "FIN")
        {
            fin = e.seconde;
            break;
        }
    }

    std::cout << "FIN " << fin << "\n";
    std::cout << "CHEMIN_COURANT " << cheminCourant << "\n";
    std::cout << "ETOILE " << (etoile ? "OUI" : "NON") << "\n";
    std::cout << "DOCUMENT " << documentSauve
              << " SUR " << changements << "\n";
    std::cout << "HORS_DOCUMENT "
              << changements - documentSauve << "\n";

    return 0;
}