#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

struct Ligne {
    int numero;
    string auteur;
    vector<int> dependances;
    string texte;
    bool gardee = true;
};

int main() {
    string motDefaut;
    int r;

    // Lire les lignes nécessaires à la reproduction du défaut.
    cin >> motDefaut >> r;

    vector<int> defaut(r);
    for (int i = 0; i < r; ++i) {
        cin >> defaut[i];
    }

    int n;
    cin >> n;

    string ligneTexte;
    getline(cin, ligneTexte);

    vector<Ligne> lignes(n);

    // Lire les informations de chaque ligne du programme.
    for (int i = 0; i < n; ++i) {
        getline(cin, ligneTexte);

        istringstream flux(ligneTexte);

        int numero, d;
        string auteur;

        flux >> numero >> auteur >> d;

        vector<int> dependances(d);
        for (int j = 0; j < d; ++j) {
            flux >> dependances[j];
        }

        string texte;
        getline(flux, texte);

        // Retirer uniquement l'espace séparateur après les dépendances.
        if (!texte.empty() && texte[0] == ' ') {
            texte.erase(0, 1);
        }

        lignes[i] = {numero, auteur, dependances, texte, true};
    }

    int essais = 0;
    int refus = 0;
    vector<int> decisives;

    // Essayer de supprimer chaque ligne de la dernière à la première.
    for (int i = n - 1; i >= 0; --i) {
        ++essais;

        lignes[i].gardee = false;

        bool compile = true;

        // Vérifier que chaque ligne gardée possède ses dépendances.
        for (int j = 0; j < n && compile; ++j) {
            if (!lignes[j].gardee) {
                continue;
            }

            for (int dependance : lignes[j].dependances) {
                bool presente = false;

                for (int k = 0; k < n; ++k) {
                    if (lignes[k].numero == dependance &&
                        lignes[k].gardee) {
                        presente = true;
                        break;
                    }
                }

                if (!presente) {
                    compile = false;
                    break;
                }
            }
        }

        // Une suppression qui empêche la compilation est refusée.
        if (!compile) {
            lignes[i].gardee = true;
            ++refus;
            continue;
        }

        // Vérifier si toutes les lignes nécessaires au défaut sont présentes.
        bool defautPresent = true;

        for (int numero : defaut) {
            bool presente = false;

            for (int j = 0; j < n; ++j) {
                if (lignes[j].numero == numero && lignes[j].gardee) {
                    presente = true;
                    break;
                }
            }

            if (!presente) {
                defautPresent = false;
                break;
            }
        }

        // Si le défaut disparaît, la ligne supprimée est décisive.
        if (!defautPresent) {
            lignes[i].gardee = true;
            decisives.push_back(lignes[i].numero);
        }
    }

    // Afficher les lignes conservées dans leur ordre initial.
    int nombreGardees = 0;

    for (const Ligne &ligne : lignes) {
        if (ligne.gardee) {
            cout << ligne.numero << " " << ligne.texte << '\n';
            ++nombreGardees;
        }
    }

    // Afficher les statistiques.
    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    // Trier les lignes décisives dans l'ordre croissant.
    sort(decisives.begin(), decisives.end());

    cout << "DECISIVES";
    for (int numero : decisives) {
        cout << " " << numero;
    }
    cout << '\n';

    // Déterminer le verdict uniquement à partir des lignes décisives.
    int plusPetiteApp = -1;

    for (int numero : decisives) {
        for (const Ligne &ligne : lignes) {
            if (ligne.numero == numero && ligne.auteur == "APP") {
                if (plusPetiteApp == -1 || numero < plusPetiteApp) {
                    plusPetiteApp = numero;
                }
            }
        }
    }

    if (plusPetiteApp != -1) {
        cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteApp << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}