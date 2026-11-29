#include <iostream>
#include <string>

int main()
{
    // Compteurs des trois actions demandées.
    int proposes = 0;
    int effaces = 0;
    int lectureSeule = 0;

    std::string nom;
    std::string motDoc;
    std::string instantDoc;
    std::string motSecours;
    std::string instantSecours;
    std::string motVerrou;
    std::string verrou;

    // Lire chaque démarrage jusqu'à la fin de l'entrée.
    while (std::cin >> nom
                    >> motDoc >> instantDoc
                    >> motSecours >> instantSecours
                    >> motVerrou >> verrou)
    {
        // Le verrou est prioritaire sur toutes les autres règles.
        if (verrou == "PRIS")
        {
            std::cout << nom << " LECTURE_SEULE\n";
            lectureSeule++;
        }
        // Aucun secours : ouvrir le document ou créer une planche vide.
        else if (instantSecours == "-")
        {
            if (instantDoc == "-")
            {
                std::cout << nom << " PLANCHE_VIDE\n";
            }
            else
            {
                std::cout << nom << " OUVRIR_DOCUMENT\n";
            }
        }
        // Le secours est le seul exemplaire disponible.
        else if (instantDoc == "-")
        {
            std::cout << nom << " PROPOSER SANS_NOM\n";
            proposes++;
        }
        else
        {
            // Convertir les instants en nombres pour les comparer.
            long long doc = std::stoll(instantDoc);
            long long secours = std::stoll(instantSecours);

            // Un secours aussi ancien ou plus ancien est périmé.
            if (secours <= doc)
            {
                std::cout << nom << " EFFACER_SECOURS\n";
                effaces++;
            }
            else
            {
                // Calculer l'avance du secours en secondes.
                long long avance = secours - doc;
                long long minutes = avance / 60;
                long long secondes = avance % 60;

                // Afficher les secondes sur exactement deux chiffres.
                std::cout << nom << " PROPOSER "
                          << minutes << ":";

                if (secondes < 10)
                {
                    std::cout << "0";
                }

                std::cout << secondes << "\n";
                proposes++;
            }
        }
    }

    // Afficher les trois compteurs, même si aucun démarrage n'a été lu.
    std::cout << "PROPOSES " << proposes << "\n";
    std::cout << "EFFACES " << effaces << "\n";
    std::cout << "LECTURE_SEULE " << lectureSeule << "\n";

    return 0;
}