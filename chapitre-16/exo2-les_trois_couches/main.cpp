#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Composant {
    string nom;
    int couche;
};

struct Instruction {
    string type;
    string a;
    string b;
};

int main() {
    unordered_map<string, int> composants;
    vector<Instruction> instructions;

    string ligne;

    // Lit toute l'entrée avant de vérifier les dépendances.
    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string commande;
        flux >> commande;

        if (commande == "COMPOSANT") {
            string nom;
            int couche;

            if (flux >> nom >> couche) {
                composants[nom] = couche;
            }
        }
        else if (commande == "UTILISE") {
            string a, b;

            if (flux >> a >> b) {
                instructions.push_back({commande, a, b});
            }
        }
        else if (commande == "TESTE") {
            string a, mot;

            if (flux >> a >> mot) {
                instructions.push_back({commande, a, mot});
            }
        }
    }

    // Compte les composants de chaque couche.
    int couche1 = 0;
    int couche2 = 0;
    int couche3 = 0;

    for (const auto& composant : composants) {
        if (composant.second == 1) {
            ++couche1;
        }
        else if (composant.second == 2) {
            ++couche2;
        }
        else if (composant.second == 3) {
            ++couche3;
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaSignales;

    // Vérifie chaque instruction dans son ordre d'origine.
    for (const Instruction& instruction : instructions) {
        auto origine = composants.find(instruction.a);

        if (instruction.type == "UTILISE") {
            auto destination = composants.find(instruction.b);

            if (origine == composants.end()
                || destination == composants.end()) {

                cout << "UTILISE "
                     << instruction.a << " "
                     << instruction.b << " INCONNU\n";

                ++inconnus;
            }
            else if (origine->second < destination->second) {

                cout << "UTILISE "
                     << instruction.a << " "
                     << instruction.b << " MONTEE\n";

                ++montees;

                // Ajoute le composant une seule fois à la liste.
                if (dejaSignales.insert(instruction.a).second) {
                    aRevoir.push_back(instruction.a);
                }
            }
            else {
                cout << "UTILISE "
                     << instruction.a << " "
                     << instruction.b << " OK\n";
            }
        }
        else if (instruction.type == "TESTE") {
            if (origine == composants.end()) {

                cout << "TESTE "
                     << instruction.a << " "
                     << instruction.b << " INCONNU\n";

                ++inconnus;
            }
            else if (origine->second == 1
                     || origine->second == 2) {

                cout << "TESTE "
                     << instruction.a << " "
                     << instruction.b << " GARDE_FOU\n";

                ++gardeFou;

                // Ajoute le composant fautif sans doublon.
                if (dejaSignales.insert(instruction.a).second) {
                    aRevoir.push_back(instruction.a);
                }
            }
            else {
                cout << "TESTE "
                     << instruction.a << " "
                     << instruction.b << " OK\n";
            }
        }
    }

    // Affiche les statistiques des trois couches.
    cout << "COUCHE1 " << couche1 << '\n';
    cout << "COUCHE2 " << couche2 << '\n';
    cout << "COUCHE3 " << couche3 << '\n';

    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    // Affiche les composants à revoir.
    cout << "A_REVOIR";

    if (aRevoir.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : aRevoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}