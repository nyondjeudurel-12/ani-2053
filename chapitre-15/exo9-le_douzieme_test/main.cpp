#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    // Lire la profondeur maximale et la valeur initiale
    int profondeur;
    long long valeur;
    cin >> profondeur >> valeur;

    // Créer les piles du passé et du futur
    vector<long long> passe;
    vector<long long> futur;

    int dernierGeste = 0;

    // Compteurs demandés
    int empiles = 0;
    int fusionnes = 0;
    int oublies = 0;

    string commande;

    // Traiter les commandes jusqu'à la fin de l'entrée
    while (cin >> commande) {

        if (commande == "AVANT") {
            int geste;
            cin >> geste;

            // Fusionner si le geste continue et que le passé existe
            if (geste != 0 && geste == dernierGeste && !passe.empty()) {
                fusionnes++;
            } else {
                // Empiler la valeur actuelle dans le passé
                dernierGeste = geste;
                passe.push_back(valeur);
                empiles++;

                // Une nouvelle action supprime le futur
                futur.clear();

                // Supprimer les instantanés les plus anciens si nécessaire
                while (passe.size() > static_cast<size_t>(profondeur)) {
                    passe.erase(passe.begin());
                    oublies++;
                }
            }
        }

        else if (commande == "POSER") {
            // Modifier la valeur du document
            cin >> valeur;
        }

        else if (commande == "FIN") {
            // Terminer le geste en cours
            dernierGeste = 0;
        }

        else if (commande == "ANNULER") {
            if (passe.empty()) {
                cout << "ANNULER RIEN\n";
            } else {
                // Envoyer la valeur actuelle dans le futur
                futur.push_back(valeur);

                // Restaurer le dernier instantané du passé
                valeur = passe.back();
                passe.pop_back();

                dernierGeste = 0;

                cout << "ANNULER " << valeur << "\n";
            }
        }

        else if (commande == "REFAIRE") {
            if (futur.empty()) {
                cout << "REFAIRE RIEN\n";
            } else {
                // Restaurer la dernière valeur du futur
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();

                dernierGeste = 0;

                cout << "REFAIRE " << valeur << "\n";
            }
        }

        else if (commande == "VIDER") {
            // Vider les deux piles et réinitialiser le geste
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    // Afficher l'état final et les statistiques
    cout << "VALEUR " << valeur << "\n";
    cout << "PASSES " << passe.size() << "\n";
    cout << "FUTURS " << futur.size() << "\n";
    cout << "EMPILES " << empiles << "\n";
    cout << "FUSIONNES " << fusionnes << "\n";
    cout << "OUBLIES " << oublies << "\n";

    return 0;
}