#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;

    // Chaque catégorie conserve l'ordre d'apparition des entrées.
    vector<string> maintenant;
    vector<string> decouper;
    vector<string> enPassant;
    vector<string> jamais;

    int offerts = 0;
    int manques = 0;
    int dettes = 0;
    int ecartes = 0;

    // Lecture des différentes entrées.
    for (int i = 0; i < n; i++)
    {
        string genre;
        string nom;

        cin >> genre >> nom;

        if (genre == "QUESTION")
        {
            string reponse;
            cin >> reponse;

            if (reponse == "OUI")
            {
                string valeur;
                string cout;

                cin >> valeur >> cout;

                // Une fonctionnalité déjà disponible est offerte.
                offerts++;
            }
            else if (reponse == "NON")
            {
                string valeur;
                string cout;

                cin >> valeur >> cout;

                manques++;

                // Classe le manque selon sa valeur et son coût.
                if (valeur == "FORTE" && cout == "FAIBLE")
                {
                    maintenant.push_back(nom);
                }
                else if (valeur == "FORTE" && cout == "ELEVE")
                {
                    decouper.push_back(nom);
                }
                else if (valeur == "FAIBLE" && cout == "FAIBLE")
                {
                    enPassant.push_back(nom);
                }
                else if (valeur == "FAIBLE" && cout == "ELEVE")
                {
                    jamais.push_back(nom);
                }
            }
        }
        else if (genre == "DETTE")
        {
            // Une dette est comptée séparément.
            dettes++;
        }
        else if (genre == "REECRITURE" ||
                 genre == "ENVIE" ||
                 genre == "CHOIX")
        {
            // Ces éléments sont écartés de la liste des manques.
            ecartes++;
        }
    }

    // Affiche les manques dans l'ordre imposé.
    for (const string& nom : maintenant)
    {
        cout << nom << " MAINTENANT\n";
    }

    for (const string& nom : decouper)
    {
        cout << nom << " DECOUPER\n";
    }

    for (const string& nom : enPassant)
    {
        cout << nom << " EN_PASSANT\n";
    }

    for (const string& nom : jamais)
    {
        cout << nom << " JAMAIS\n";
    }

    // Détermine l'état final de la liste.
    string liste;

    if (manques == 0)
    {
        liste = "VIDE";
    }
    else if (manques >= 3 && jamais.empty())
    {
        liste = "SANS_REFUS";
    }
    else
    {
        liste = "DECIDEE";
    }

    // Affiche les cinq statistiques finales.
    cout << "OFFERTS " << offerts << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DETTES " << dettes << '\n';
    cout << "ECARTES " << ecartes << '\n';
    cout << "LISTE " << liste << '\n';

    return 0;
}
