#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    string ligne;

    // Compteurs des éléments du fichier OBJ.
    long long sommets = 0;
    long long uv = 0;
    long long normales = 0;
    long long faces = 0;
    long long triangles = 0;

    // Informations sur les UV et les objets.
    bool uvUtilisees = false;
    string objets[10000];
    int nombreObjets = 0;

    // Lecture du fichier ligne par ligne.
    while (getline(cin, ligne))
    {
        istringstream flux(ligne);
        string type;

        if (!(flux >> type))
            continue;

        // Compte les sommets.
        if (type == "v")
        {
            sommets++;
        }
        // Compte les coordonnées de texture.
        else if (type == "vt")
        {
            uv++;
        }
        // Compte les normales.
        else if (type == "vn")
        {
            normales++;
        }
        // Enregistre les objets.
        else if (type == "o")
        {
            string nom;

            if (flux >> nom)
            {
                objets[nombreObjets++] = nom;
            }
        }
        // Analyse les faces et les UV réellement utilisées.
        else if (type == "f")
        {
            faces++;

            string coin;
            long long nombreCoins = 0;

            while (flux >> coin)
            {
                nombreCoins++;

                // Cherche le deuxième champ du coin.
                size_t premierSlash = coin.find('/');

                if (premierSlash != string::npos)
                {
                    size_t deuxiemeSlash =
                        coin.find('/', premierSlash + 1);

                    string numeroUV;

                    if (deuxiemeSlash == string::npos)
                    {
                        numeroUV = coin.substr(premierSlash + 1);
                    }
                    else
                    {
                        numeroUV = coin.substr(
                            premierSlash + 1,
                            deuxiemeSlash - premierSlash - 1
                        );
                    }

                    // Une UV est utilisée si son numéro existe.
                    if (!numeroUV.empty())
                    {
                        uvUtilisees = true;
                    }
                }
            }

            // Une face de k coins produit k - 2 triangles.
            if (nombreCoins >= 3)
            {
                triangles += nombreCoins - 2;
            }
        }
    }

    // Affichage des sept lignes demandées.
    cout << "SOMMETS " << sommets << "\n";
    cout << "UV " << uv << "\n";
    cout << "NORMALES " << normales << "\n";
    cout << "FACES " << faces << "\n";
    cout << "TRIANGLES " << triangles << "\n";

    cout << "UV_UTILISEES "
         << (uvUtilisees ? "OUI" : "NON") << "\n";

    cout << "OBJETS " << nombreObjets;

    // Affiche les noms des objets dans leur ordre d'apparition.
    for (int i = 0; i < nombreObjets; i++)
    {
        cout << " " << objets[i];
    }

    cout << "\n";

    return 0;
}