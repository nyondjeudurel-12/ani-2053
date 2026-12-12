#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <set>

using namespace std;

int main() {
    // Enregistrer les noms proposés par le moteur.
    set<string> offres;

    // Compter les calculs de chaque nom.
    map<string, int> calculs;

    // Conserver l'ordre de première apparition des calculs.
    vector<string> ordreCalculs;

    // Compter toutes les lignes APPELLE.
    int appels = 0;

    string ligne;

    // Lire toute l'entrée jusqu'à la fin.
    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        string premier, deuxieme, nom;
        stringstream flux(ligne);

        flux >> premier;

        if (premier == "OFFRE") {
            // Le moteur propose une fonctionnalité.
            flux >> nom;
            offres.insert(nom);
        }
        else {
            flux >> deuxieme >> nom;

            if (deuxieme == "CALCULE") {
                // Ajouter le nom à l'ordre seulement lors de sa première apparition.
                if (calculs.find(nom) == calculs.end()) {
                    ordreCalculs.push_back(nom);
                    calculs[nom] = 0;
                }

                // Compter chaque endroit où l'éditeur effectue ce calcul.
                calculs[nom]++;
            }
            else if (deuxieme == "APPELLE") {
                // Compter chaque demande adressée au moteur.
                appels++;
            }
        }
    }

    int manques = 0;
    int doublons = 0;

    string premierManque = "AUCUN";
    int maximumCalculs = -1;

    // Parcourir les noms dans leur ordre de première apparition.
    for (const string& nom : ordreCalculs) {
        int nombre = calculs[nom];

        if (offres.find(nom) != offres.end()) {
            // Le moteur offre déjà ce que l'éditeur calcule.
            cout << nom << " DOUBLON " << nombre << '\n';
            doublons++;
        }
        else {
            // Le moteur ne propose pas ce calcul.
            cout << nom << " MANQUE " << nombre << '\n';
            manques++;

            // Mettre à jour le manque le plus fréquent.
            // Le signe > conserve le premier en cas d'égalité.
            if (nombre > maximumCalculs) {
                maximumCalculs = nombre;
                premierManque = nom;
            }
        }
    }

    // Afficher les quatre lignes récapitulatives.
    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "PREMIER_MANQUE " << premierManque << '\n';

    return 0;
}