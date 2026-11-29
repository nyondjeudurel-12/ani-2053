#include <iostream>
#include <string>
#include <vector>
#include <sstream>

// Informations calculées pour une modification.
struct Modification
{
    std::string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
    bool blocOuvert = false;
};

// Ferme le bloc courant lorsqu'on change de fichier ou de modification.
void fermerBloc(Modification& modification)
{
    modification.blocOuvert = false;
}

int main()
{
    std::vector<Modification> modifications;

    Modification* actuelle = nullptr;
    bool fichierExistant = false;

    std::string ligne;

    // Lecture de toutes les lignes de l'entrée.
    while (std::getline(std::cin, ligne))
    {
        // Ignorer les lignes vides.
        if (ligne.empty())
        {
            continue;
        }

        std::istringstream flux(ligne);
        std::string commande;

        flux >> commande;

        // Début d'une nouvelle modification.
        if (commande == "PATCH")
        {
            std::string nom;
            flux >> nom;

            modifications.push_back(Modification{});
            actuelle = &modifications.back();
            actuelle->nom = nom;

            fichierExistant = false;
        }
        // Début d'un nouveau fichier.
        else if (commande == "FICHIER")
        {
            std::string nomFichier;
            std::string statut;

            flux >> nomFichier >> statut;

            // Un nouveau fichier termine le bloc du fichier précédent.
            if (actuelle != nullptr)
            {
                fermerBloc(*actuelle);
            }

            fichierExistant = (statut == "EXISTANT");
        }
        // Lecture d'une ligne ajoutée, retirée ou conservée.
        else if (actuelle != nullptr)
        {
            char signe = ligne[0];

            if (signe == '+' || signe == '-')
            {
                actuelle->lignes++;

                if (fichierExistant)
                {
                    // Un nouveau bloc commence après une ligne conservée.
                    if (!actuelle->blocOuvert)
                    {
                        actuelle->contacts++;
                        actuelle->blocOuvert = true;
                    }

                    // Compter uniquement les lignes retirées des fichiers existants.
                    if (signe == '-')
                    {
                        actuelle->touchees++;
                    }
                }
            }
            else if (signe == '=')
            {
                // Une ligne conservée coupe le bloc de contact.
                fermerBloc(*actuelle);
            }
        }
    }

    // Aucune modification reçue.
    if (modifications.empty())
    {
        std::cout << "AUCUN\n";
        return 0;
    }

    // Déterminer la modification la plus sûre et la plus courte.
    int indicePlusSur = 0;
    int indicePlusCourt = 0;

    for (std::size_t i = 0; i < modifications.size(); ++i)
    {
        const Modification& m = modifications[i];

        const Modification& plusSure = modifications[indicePlusSur];
        const Modification& plusCourte = modifications[indicePlusCourt];

        int risque = m.contacts + m.touchees;
        int risquePlusSur = plusSure.contacts + plusSure.touchees;

        // En cas d'égalité, conserver la première modification.
        if (risque < risquePlusSur)
        {
            indicePlusSur = static_cast<int>(i);
        }

        if (m.lignes < plusCourte.lignes)
        {
            indicePlusCourt = static_cast<int>(i);
        }
    }

    // Afficher les résultats de chaque modification.
    for (const Modification& m : modifications)
    {
        int risque = m.contacts + m.touchees;

        std::cout << m.nom
                  << " LIGNES " << m.lignes
                  << " CONTACTS " << m.contacts
                  << " TOUCHEES " << m.touchees
                  << " RISQUE " << risque
                  << " VERDICT " << (m.touchees == 0 ? "AJOUT" : "MODIFICATION")
                  << "\n";
    }

    // Afficher la modification la plus sûre et la plus courte.
    std::cout << "LE_PLUS_SUR " << modifications[indicePlusSur].nom << "\n";
    std::cout << "LE_PLUS_COURT " << modifications[indicePlusCourt].nom << "\n";

    return 0;
}