#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    // Lecture des coûts des quatre questions
    string mot;
    long long c1, c2, c3, c4;

    cin >> mot >> c1 >> c2 >> c3 >> c4;

    // Lecture du nombre de défauts
    int n;
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;

    long long totalMinutes = 0;

    // Liste des défauts ayant coûté plus de 60 minutes
    vector<string> plusUneHeure;

    // Traitement de chaque défaut
    for (int i = 0; i < n; i++)
    {
        string nom;
        string arriveLabel, arrive;
        string luLabel, lu;
        string ailleursLabel, ailleurs;
        string temoinLabel, temoin;

        // Lecture complète des quatre réponses
        cin >> nom
            >> arriveLabel >> arrive
            >> luLabel >> lu
            >> ailleursLabel >> ailleurs
            >> temoinLabel >> temoin;

        int questions = 0;
        long long minutes = 0;
        string etage;

        // Question 1 : la valeur arrive-t-elle ?
        questions++;
        minutes += c1;

        if (arrive == "NON")
        {
            etage = "CHEZ_VOUS";
        }
        else
        {
            // Question 2 : quelqu'un lit-il cette valeur ?
            questions++;
            minutes += c2;

            if (lu == "NON")
            {
                etage = "EN_DESSOUS";
            }
            else
            {
                // Question 3 : est-ce que ça marche ailleurs ?
                questions++;
                minutes += c3;

                if (ailleurs == "ECHOUE")
                {
                    etage = "EN_DESSOUS";
                }
                else
                {
                    // Question 4 : le programme témoin reproduit-il le défaut ?
                    questions++;
                    minutes += c4;

                    if (temoin == "REPRODUIT")
                    {
                        etage = "EN_DESSOUS";
                    }
                    else
                    {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        // Mise à jour des statistiques
        if (etage == "CHEZ_VOUS")
        {
            chezVous++;
        }
        else
        {
            enDessous++;
        }

        totalMinutes += minutes;

        // Enregistrement des défauts ayant dépassé 60 minutes
        if (minutes > 60)
        {
            plusUneHeure.push_back(nom);
        }

        // Affichage du résultat du défaut
        cout << nom << " " << etage << " "
             << questions << " " << minutes << '\n';
    }

    // Affichage du bilan final
    cout << "CHEZ_VOUS " << chezVous << '\n';
    cout << "EN_DESSOUS " << enDessous << '\n';
    cout << "MINUTES " << totalMinutes << '\n';

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : plusUneHeure)
        {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}
