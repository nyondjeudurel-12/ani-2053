#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_set>

using namespace std;

// Représente un fichier demandé à un moment précis.
struct Besoin {
    string nom;
    string moment;
};

// Vérifie si un élément existe dans un ensemble.
bool contient(const unordered_set<string> &ensemble, const string &valeur) {
    return ensemble.find(valeur) != ensemble.end();
}

int main() {
    vector<Besoin> besoins;
    vector<string> actions;

    unordered_set<string> fichiersLivres;
    unordered_set<string> fichiersDisponibles;

    string ligne;

    // Lit toutes les déclarations jusqu'à la fin de l'entrée.
    while (getline(cin, ligne)) {
        stringstream flux(ligne);
        string commande;

        if (!(flux >> commande)) {
            continue;
        }

        if (commande == "BESOIN") {
            Besoin besoin;

            if (flux >> besoin.nom >> besoin.moment) {
                besoins.push_back(besoin);
            }
        } else if (commande == "LIVRE") {
            string nom;

            if (flux >> nom) {
                fichiersLivres.insert(nom);
                fichiersDisponibles.insert(nom);
            }
        } else if (commande == "SEANCE") {
            string action;

            // Conserve les actions dans leur ordre, y compris les répétitions.
            while (flux >> action) {
                actions.push_back(action);
            }
        }
    }

    // Construit les moments à vérifier dans l'ordre demandé.
    vector<string> moments;
    moments.push_back("LANCEMENT");

    for (const string &action : actions) {
        moments.push_back(action);
    }

    int nombreEssais = 0;
    int nombreAjoutes = 0;

    // Rejoue les essais jusqu'à ce qu'aucun fichier ne manque.
    while (true) {
        ++nombreEssais;

        bool manqueTrouve = false;

        // Vérifie les moments depuis le lancement.
        for (const string &moment : moments) {

            // Parcourt les besoins dans leur ordre de déclaration.
            for (const Besoin &besoin : besoins) {
                if (besoin.moment != moment) {
                    continue;
                }

                if (!contient(fichiersDisponibles, besoin.nom)) {
                    cout << "ESSAI " << nombreEssais
                         << " " << moment
                         << " MANQUE " << besoin.nom << '\n';

                    // Ajoute le fichier pour les essais suivants.
                    fichiersDisponibles.insert(besoin.nom);
                    ++nombreAjoutes;

                    manqueTrouve = true;
                    break;
                }
            }

            // Un seul manque est signalé par essai.
            if (manqueTrouve) {
                break;
            }
        }

        if (manqueTrouve) {
            // Le prochain essai recommencera au lancement.
            continue;
        }

        // Un essai complet sans manque termine la simulation.
        cout << "ESSAI " << nombreEssais << " OK\n";
        break;
    }

    // Prépare la liste des moments réellement essayés.
    unordered_set<string> momentsEssayes;
    momentsEssayes.insert("LANCEMENT");

    for (const string &action : actions) {
        momentsEssayes.insert(action);
    }

    // Recherche les risques dans l'ordre des besoins déclarés.
    vector<string> risques;
    unordered_set<string> risquesDejaAjoutes;

    for (const Besoin &besoin : besoins) {
        bool momentInconnu = !contient(momentsEssayes, besoin.moment);
        bool fichierNonLivre = !contient(fichiersLivres, besoin.nom);

        if (momentInconnu && fichierNonLivre &&
            !contient(risquesDejaAjoutes, besoin.nom)) {

            risques.push_back(besoin.nom);
            risquesDejaAjoutes.insert(besoin.nom);
        }
    }

    // Affiche le bilan final.
    cout << "ESSAIS " << nombreEssais << '\n';
    cout << "AJOUTES " << nombreAjoutes << '\n';

    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string &risque : risques) {
            cout << " " << risque;
        }
    }

    cout << '\n';

    return 0;
}