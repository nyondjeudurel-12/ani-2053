#include <iostream>
#include <string>
#include <vector>

int main()
{
    // Lecture du nombre d'avertissements avant et après.
    std::string mot;
    int avertissementsAvant, avertissementsApres;

    std::cin >> mot >> avertissementsAvant >> avertissementsApres;

    // Lecture du nombre total de tests et des échecs.
    int totalTests, echecs;

    std::cin >> mot >> totalTests >> echecs;

    // Lecture des dimensions des deux captures.
    int hauteur, largeur;

    std::cin >> mot >> hauteur >> largeur;

    std::vector<std::string> captureAvant(hauteur);
    std::vector<std::string> captureApres(hauteur);

    // Lire entièrement la capture avant.
    for (int i = 0; i < hauteur; ++i)
    {
        std::cin >> captureAvant[i];
    }

    // Lire entièrement la capture après.
    for (int i = 0; i < hauteur; ++i)
    {
        std::cin >> captureApres[i];
    }

    // Lecture du résultat de l'utilisation.
    std::string usage;
    std::cin >> mot >> usage;

    int coutTotal = 0;
    int preuveEchouee = 0;
    bool continuer = true;

    // Preuve 1 : compilation (30 secondes).
    coutTotal += 30;

    if (avertissementsApres <= avertissementsAvant)
    {
        std::cout << "1 COMPILATION OK\n";
    }
    else
    {
        int difference = avertissementsApres - avertissementsAvant;

        std::cout << "1 COMPILATION ECHEC +" << difference << "\n";

        preuveEchouee = 1;
        continuer = false;
    }

    // Preuve 2 : tests (60 secondes).
    if (continuer)
    {
        coutTotal += 60;

        if (totalTests == 0)
        {
            std::cout << "2 TESTS ECHEC AUCUN_TEST\n";

            preuveEchouee = 2;
            continuer = false;
        }
        else if (echecs > 0)
        {
            std::cout << "2 TESTS ECHEC " << echecs << "\n";

            preuveEchouee = 2;
            continuer = false;
        }
        else
        {
            std::cout << "2 TESTS OK " << totalTests << "\n";
        }
    }
    else
    {
        std::cout << "2 TESTS NON_JOUEE\n";
    }

    // Preuve 3 : comparaison des captures (180 secondes).
    if (continuer)
    {
        coutTotal += 180;

        int differences = 0;
        int premiereLigne = 0;
        int premiereColonne = 0;

        // Comparaison pixel par pixel, de gauche à droite et de haut en bas.
        for (int i = 0; i < hauteur; ++i)
        {
            for (int j = 0; j < largeur; ++j)
            {
                if (captureAvant[i][j] != captureApres[i][j])
                {
                    differences++;

                    // Conserver la position du premier pixel différent.
                    if (premiereLigne == 0)
                    {
                        premiereLigne = i + 1;
                        premiereColonne = j + 1;
                    }
                }
            }
        }

        if (differences == 0)
        {
            std::cout << "3 CAPTURES OK\n";
        }
        else
        {
            std::cout << "3 CAPTURES ECHEC "
                      << differences << " "
                      << premiereLigne << " "
                      << premiereColonne << "\n";

            preuveEchouee = 3;
            continuer = false;
        }
    }
    else
    {
        std::cout << "3 CAPTURES NON_JOUEE\n";
    }

    // Preuve 4 : utilisation pendant dix minutes (600 secondes).
    if (continuer)
    {
        coutTotal += 600;

        if (usage == "RAS")
        {
            std::cout << "4 USAGE OK\n";
        }
        else
        {
            std::cout << "4 USAGE ECHEC\n";

            preuveEchouee = 4;
        }
    }
    else
    {
        std::cout << "4 USAGE NON_JOUEE\n";
    }

    // Affichage du coût et du verdict final.
    std::cout << "COUT " << coutTotal << "\n";

    if (preuveEchouee == 0)
    {
        std::cout << "VERDICT RIEN_CASSE\n";
    }
    else
    {
        std::cout << "VERDICT CASSE " << preuveEchouee << "\n";
    }

    return 0;
}