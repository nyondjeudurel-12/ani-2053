#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
    vector<int> inclusions;
    bool estInclus = false;
};

// Calcule les lignes accessibles depuis un fichier sans doublons.
long long calculerAvec(int depart, const vector<Fichier>& fichiers) {
    vector<bool> visite(fichiers.size(), false);
    vector<int> pile;

    pile.push_back(depart);

    long long total = 0;

    while (!pile.empty()) {
        int actuel = pile.back();
        pile.pop_back();

        if (visite[actuel]) {
            continue;
        }

        visite[actuel] = true;
        total += fichiers[actuel].lignes;

        // Explore les fichiers inclus.
        for (int suivant : fichiers[actuel].inclusions) {
            if (!visite[suivant]) {
                pile.push_back(suivant);
            }
        }
    }

    return total;
}

int main() {
    int n;

    if (!(cin >> n)) {
        return 0;
    }

    vector<Fichier> fichiers(n);

    unordered_map<string, int> indices;

    // Lit les fichiers et mémorise leurs positions.
    for (int i = 0; i < n; ++i) {
        cin >> fichiers[i].nom
            >> fichiers[i].lieu
            >> fichiers[i].lignes;

        indices[fichiers[i].nom] = i;
    }

    int m;
    cin >> m;

    // Lit les relations d'inclusion.
    for (int i = 0; i < m; ++i) {
        string a, b;
        cin >> a >> b;

        int source = indices[a];
        int cible = indices[b];

        fichiers[source].inclusions.push_back(cible);
        fichiers[cible].estInclus = true;
    }

    // Identifie les points d'entrée dans l'ordre initial.
    vector<int> entrees;

    for (int i = 0; i < n; ++i) {
        if (!fichiers[i].estInclus) {
            entrees.push_back(i);
        }
    }

    long long totalEntrees = 0;
    long long meilleurAvec = -1;
    int meilleurIndice = -1;

    // Affiche les mesures de chaque point d'entrée.
    for (int indice : entrees) {
        long long seul = fichiers[indice].lignes;
        long long avec = calculerAvec(indice, fichiers);

        cout << fichiers[indice].nom
             << " SEUL " << seul
             << " AVEC " << avec << '\n';

        totalEntrees += seul;

        // Le premier gagne en cas d'égalité.
        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            meilleurIndice = indice;
        }
    }

    // Calcule les totaux par lieu en conservant leur ordre.
    vector<string> lieux;
    vector<long long> totauxLieux;

    long long total = 0;

    for (const Fichier& fichier : fichiers) {
        total += fichier.lignes;

        int position = -1;

        for (int i = 0; i < static_cast<int>(lieux.size()); ++i) {
            if (lieux[i] == fichier.lieu) {
                position = i;
                break;
            }
        }

        if (position == -1) {
            lieux.push_back(fichier.lieu);
            totauxLieux.push_back(fichier.lignes);
        } else {
            totauxLieux[position] += fichier.lignes;
        }
    }

    // Affiche les totaux de chaque lieu.
    for (int i = 0; i < static_cast<int>(lieux.size()); ++i) {
        cout << "LIEU " << lieux[i]
             << " " << totauxLieux[i] << '\n';
    }

    // Calcule les statistiques générales.
    long long cachees = total - totalEntrees;

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << totalEntrees << '\n';
    cout << "CACHEES " << cachees << '\n';

    // Détermine le meilleur point de départ.
    if (meilleurIndice == -1) {
        cout << "COMMENCER_PAR AUCUN\n";
    } else {
        cout << "COMMENCER_PAR "
             << fichiers[meilleurIndice].nom << '\n';
    }

    // Calcule le pourcentage du meilleur point d'entrée.
    long long part = 0;

    if (meilleurIndice != -1 && total > 0) {
        part = meilleurAvec * 100 / total;
    }

    cout << "PART " << part << '\n';

    return 0;
}