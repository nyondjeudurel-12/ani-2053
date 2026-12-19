#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // Lire les paramètres de la pile d'instantanés
    unsigned long long taille, profondeur, budget;
    cin >> taille >> profondeur >> budget;

    // Calculer le coût mémoire d'un élément supplémentaire
    unsigned long long parElement = taille * profondeur;

    unsigned long long nombrePlanches = 0;
    unsigned long long n;

    // Lire les tailles de planche jusqu'à la fin de l'entrée
    while (cin >> n) {
        // Calculer le coût total de la planche
        unsigned long long coutTotal = parElement * n;

        // Arrondir les mébioctets au centième, moitié vers le haut
        unsigned long long centiemes =
            (coutTotal * 100ULL + 524288ULL) / 1048576ULL;

        unsigned long long partieEntiere = centiemes / 100ULL;
        unsigned long long partieDecimale = centiemes % 100ULL;

        // Déterminer si la pile tient dans le budget
        string verdict;
        if (coutTotal <= budget) {
            verdict = "INSTANTANE";
        } else {
            verdict = "INVERSE";
        }

        // Afficher le résultat avec exactement deux décimales
        cout << n
             << " COUT " << coutTotal
             << " MIO " << partieEntiere << "."
             << setw(2) << setfill('0') << partieDecimale
             << setfill(' ')
             << " VERDICT " << verdict << "\n";

        nombrePlanches++;
    }

    // Afficher les trois lignes finales
    cout << "PLANCHES " << nombrePlanches << "\n";
    cout << "PAR_ELEMENT " << parElement << "\n";
    cout << "SEUIL " << budget / parElement << "\n";

    return 0;
}