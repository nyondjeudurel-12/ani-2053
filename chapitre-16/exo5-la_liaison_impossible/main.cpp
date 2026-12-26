#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Noeud {
    string nom;
    unordered_map<string, string> entrees;
    unordered_map<string, string> sorties;
};

struct Lien {
    int source;
    string sortie;
    int destination;
    string entree;
    bool fautif;
};

struct Demande {
    string a;
    string sortie;
    string b;
    string entree;
};

// Vérifie si un chemin existe entre deux nœuds.
bool existeChemin(
    int depart,
    int arrivee,
    const vector<Noeud>& noeuds,
    const vector<Lien>& liens
) {
    vector<bool> visite(noeuds.size(), false);
    vector<int> pile;

    pile.push_back(depart);

    while (!pile.empty()) {
        int actuel = pile.back();
        pile.pop_back();

        if (actuel == arrivee) {
            return true;
        }

        if (visite[actuel]) {
            continue;
        }

        visite[actuel] = true;

        // Parcourt les liens sortants du nœud actuel.
        for (const Lien& lien : liens) {
            if (lien.source == actuel &&
                !visite[lien.destination]) {
                pile.push_back(lien.destination);
            }
        }
    }

    return false;
}

int main() {
    string politique;

    if (!(cin >> politique)) {
        return 0;
    }

    vector<Noeud> noeuds;
    unordered_map<string, int> indices;

    vector<Demande> demandes;

    // Stocke les conversions dirigées.
    unordered_set<string> conversions;

    string commande;

    // Lit les déclarations et les demandes dans l'ordre.
    while (cin >> commande) {

        if (commande == "NOEUD") {
            string nom;
            cin >> nom;

            int indice = static_cast<int>(noeuds.size());

            indices[nom] = indice;

            Noeud noeud;
            noeud.nom = nom;

            noeuds.push_back(noeud);
        }

        else if (commande == "ENTREE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;

            auto trouve = indices.find(nom);

            if (trouve != indices.end()) {
                noeuds[trouve->second].entrees[prise] = type;
            }
        }

        else if (commande == "SORTIE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;

            auto trouve = indices.find(nom);

            if (trouve != indices.end()) {
                noeuds[trouve->second].sorties[prise] = type;
            }
        }

        else if (commande == "CONVERSION") {
            string de, vers;
            cin >> de >> vers;

            conversions.insert(de + "\n" + vers);
        }

        else if (commande == "LIER") {
            Demande demande;

            cin >> demande.a
                >> demande.sortie
                >> demande.b
                >> demande.entree;

            demandes.push_back(demande);
        }
    }

    vector<Lien> liens;

    int fautifs = 0;
    int signales = 0;

    // Traite les demandes dans leur ordre d'apparition.
    for (const Demande& demande : demandes) {

        auto trouveA = indices.find(demande.a);
        auto trouveB = indices.find(demande.b);

        // Vérifie l'existence des deux nœuds.
        if (trouveA == indices.end() ||
            trouveB == indices.end()) {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE NOEUD_INCONNU\n";

            continue;
        }

        int a = trouveA->second;
        int b = trouveB->second;

        // Un nœud ne peut pas se relier à lui-même.
        if (a == b) {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE MEME_NOEUD\n";

            continue;
        }

        auto sortie = noeuds[a].sorties.find(demande.sortie);
        auto entree = noeuds[b].entrees.find(demande.entree);

        // Vérifie le sens des prises avant leur existence.
        bool mauvaisSens =
            noeuds[a].entrees.find(demande.sortie)
                != noeuds[a].entrees.end()
            ||
            noeuds[b].sorties.find(demande.entree)
                != noeuds[b].sorties.end();

        if (mauvaisSens) {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE SENS\n";

            continue;
        }

        // Vérifie que les deux prises existent.
        if (sortie == noeuds[a].sorties.end() ||
            entree == noeuds[b].entrees.end()) {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE PRISE_INCONNUE\n";

            continue;
        }

        // Vérifie la compatibilité des types.
        bool typeCompatible =
            sortie->second == entree->second;

        if (!typeCompatible) {
            string cle = sortie->second + "\n" + entree->second;

            typeCompatible = conversions.find(cle)
                != conversions.end();
        }

        bool typeFautif = !typeCompatible;

        // La politique EMPECHER refuse les types incompatibles.
        if (typeFautif && politique == "EMPECHER") {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE TYPE\n";

            continue;
        }

        // Vérifie qu'aucune boucle ne sera créée.
        if (existeChemin(b, a, noeuds, liens)) {

            cout << "LIER "
                 << demande.a << " "
                 << demande.sortie << " "
                 << demande.b << " "
                 << demande.entree
                 << " REFUSE BOUCLE\n";

            continue;
        }

        // Cherche un ancien lien sur cette entrée.
        bool remplace = false;

        for (size_t i = 0; i < liens.size(); ++i) {

            if (liens[i].destination == b &&
                liens[i].entree == demande.entree) {

                liens.erase(liens.begin() + i);

                remplace = true;
                break;
            }
        }

        // Ajoute le nouveau lien.
        liens.push_back({
            a,
            demande.sortie,
            b,
            demande.entree,
            typeFautif
        });

        // Détermine le résultat affiché.
        cout << "LIER "
             << demande.a << " "
             << demande.sortie << " "
             << demande.b << " "
             << demande.entree << " ";

        if (typeFautif && politique == "SIGNALER") {
            cout << "ROUGE\n";
        }
        else {
            cout << "ACCEPTE";

            if (remplace) {
                cout << " REMPLACE";
            }

            cout << '\n';
        }
    }

    // Calcule les statistiques des liens restants.
    for (const Lien& lien : liens) {
        if (lien.fautif) {
            ++fautifs;
        }
    }

    if (politique == "SIGNALER") {
        signales = fautifs;
    }

    // Construit l'ordre d'évaluation.
    vector<bool> ecrit(noeuds.size(), false);
    vector<int> ordre;

    int nombreEcrits = 0;

    // Effectue des passes dans l'ordre de déclaration.
    while (nombreEcrits < static_cast<int>(noeuds.size())) {

        bool progression = false;

        for (int i = 0; i < static_cast<int>(noeuds.size()); ++i) {

            if (ecrit[i]) {
                continue;
            }

            bool pret = true;

            // Toutes les sources doivent déjà être écrites.
            for (const Lien& lien : liens) {

                if (lien.destination == i &&
                    !ecrit[lien.source]) {

                    pret = false;
                    break;
                }
            }

            if (pret) {
                ecrit[i] = true;
                ordre.push_back(i);

                ++nombreEcrits;
                progression = true;
            }
        }

        // Protection contre un graphe impossible à ordonner.
        if (!progression) {
            break;
        }
    }

    // Affiche les statistiques finales.
    cout << "LIENS " << liens.size() << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    }
    else {
        for (int indice : ordre) {
            cout << " " << noeuds[indice].nom;
        }
    }

    cout << '\n';

    // Détermine si le graphe peut être exécuté.
    if (fautifs > 0 || nombreEcrits != static_cast<int>(noeuds.size())) {
        cout << "EXECUTION ECHEC\n";
    }
    else {
        cout << "EXECUTION OK\n";
    }

    return 0;
}