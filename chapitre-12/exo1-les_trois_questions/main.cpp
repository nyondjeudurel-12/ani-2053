#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    // Lire les parties de l'outil qui ne doivent pas être modifiées.
    string mot;
    int k;
    cin >> mot >> k;

    vector<string> intouchables;

    for (int i = 0; i < k; i++)
    {
        string partie;
        cin >> partie;
        intouchables.push_back(partie);
    }

    // Lire le nombre de composants à analyser.
    int n;
    cin >> n;

    // Compteurs des statistiques finales.
    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;

    // Conserver les noms des composants prêts.
    vector<string> prets;

    // Analyser chaque composant.
    for (int i = 0; i < n; i++)
    {
        string nom;
        int b;

        cin >> nom >> b;

        // Lire les besoins du composant.
        vector<string> besoins;

        for (int j = 0; j < b; j++)
        {
            string besoin;
            cin >> besoin;
            besoins.push_back(besoin);
        }

        // Lire les parties modifiées par le composant.
        int t;
        cin >> t;

        vector<string> modifications;

        for (int j = 0; j < t; j++)
        {
            string partie;
            cin >> partie;
            modifications.push_back(partie);
        }

        // Lire le nombre de tests déjà existants.
        int e;
        cin >> e;

        // QUESTION 1 : déterminer le lieu du composant.
        string lieu = "FICHIER_PUR";

        // Les besoins liés à la glue sont prioritaires.
        for (const string& besoin : besoins)
        {
            if (besoin == "FENETRE" ||
                besoin == "SOURIS" ||
                besoin == "CLAVIER" ||
                besoin == "GPU")
            {
                lieu = "GLUE";
                break;
            }
        }

        // Si aucun besoin de glue, vérifier les besoins nécessitant une séparation.
        if (lieu != "GLUE")
        {
            for (const string& besoin : besoins)
            {
                if (besoin == "DISQUE" ||
                    besoin == "HORLOGE" ||
                    besoin == "RESEAU")
                {
                    lieu = "DECOUPER";
                    break;
                }
            }
        }

        // Compter les composants qui vivent dans un fichier pur.
        if (lieu == "FICHIER_PUR")
        {
            purs++;
        }

        // QUESTION 2 : vérifier les parties intouchables.
        string touche = "INTACT";

        for (const string& partie : modifications)
        {
            if (find(intouchables.begin(), intouchables.end(), partie)
                != intouchables.end())
            {
                touche = "REVOIR " + partie;
                aRevoir++;
                break;
            }
        }

        // QUESTION 3 : déterminer si les tests existent déjà.
        string filet;

        if (e == 0)
        {
            filet = "FILET_D_ABORD";
            filetsAPoser++;
        }
        else
        {
            filet = "FILET_EXISTANT";
        }

        // Un composant est prêt s'il est intact et possède des tests.
        if (touche == "INTACT" && filet == "FILET_EXISTANT")
        {
            prets.push_back(nom);
        }

        // Afficher le résultat du composant.
        cout << nom << " " << lieu << " "
             << touche << " " << filet << "\n";
    }

    // Afficher les statistiques finales.
    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << aRevoir << "\n";
    cout << "FILETS_A_POSER " << filetsAPoser << "\n";

    // Afficher les composants prêts ou AUCUN.
    cout << "PRETS";

    if (prets.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : prets)
        {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}