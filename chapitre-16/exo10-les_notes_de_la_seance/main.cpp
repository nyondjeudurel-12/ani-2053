#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// Représente une note conservée pendant la séance.
struct Note {
    string heure;
    string genre;
    int secondes;
    int valeur;
    int cout;
    string nom;
};

// Représente une correction unique.
struct Correction {
    string nom;
    int valeur;
    int cout;
    int position;
};

int main() {
    vector<Correction> corrections;
    vector<string> abandons;

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandonsCount = 0;
    int annulations = 0;

    string premiereAnnulation = "AUCUNE";
    string ligne;

    // Lit les notes jusqu'à la fin de l'entrée.
    while (getline(cin, ligne)) {
        stringstream flux(ligne);

        Note note;

        if (!(flux >> note.heure >> note.genre
                   >> note.secondes >> note.valeur
                   >> note.cout >> note.nom)) {
            continue;
        }

        // Ignore entièrement les hésitations de moins de 3 secondes.
        if (note.genre == "HESITATION" && note.secondes < 3) {
            continue;
        }

        ++notes;

        // Met à jour le compteur correspondant au genre.
        if (note.genre == "HESITATION") {
            ++hesitations;
        } else if (note.genre == "QUESTION") {
            ++questions;
        } else if (note.genre == "CONTOURNEMENT") {
            ++contournements;
        } else if (note.genre == "NON_ESSAYE") {
            ++nonEssayes;
        } else if (note.genre == "ABANDON") {
            ++abandonsCount;
            abandons.push_back(note.nom);
        } else if (note.genre == "ANNULATION") {
            ++annulations;

            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = note.heure;
            }
        }

        // Recherche si cette correction existe déjà.
        auto trouve = find_if(
            corrections.begin(),
            corrections.end(),
            [&note](const Correction &correction) {
                return correction.nom == note.nom;
            }
        );

        if (trouve == corrections.end()) {
            // Première note conservée pour cette correction.
            Correction correction;

            correction.nom = note.nom;
            correction.valeur = note.valeur;
            correction.cout = note.cout;
            correction.position = static_cast<int>(corrections.size());

            corrections.push_back(correction);
        } else {
            // Conserve la valeur maximale des notes de cette correction.
            if (note.valeur > trouve->valeur) {
                trouve->valeur = note.valeur;
            }
        }
    }

    // Sépare les corrections selon leur coût.
    vector<Correction> jourMeme;
    vector<Correction> ensuite;

    for (const Correction &correction : corrections) {
        if (correction.cout <= 5) {
            jourMeme.push_back(correction);
        } else {
            ensuite.push_back(correction);
        }
    }

    // Classe les corrections restantes selon les règles demandées.
    sort(ensuite.begin(), ensuite.end(),
         [](const Correction &a, const Correction &b) {
             if (a.valeur != b.valeur) {
                 return a.valeur > b.valeur;
             }

             if (a.cout != b.cout) {
                 return a.cout < b.cout;
             }

             return a.position < b.position;
         });

    // Affiche les sept premiers compteurs.
    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandonsCount << '\n';
    cout << "ANNULATIONS " << annulations << '\n';

    cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';

    // Affiche tous les abandons dans leur ordre d'apparition.
    cout << "LE_PLUS_GRAVE";

    if (abandons.empty()) {
        cout << " AUCUN";
    } else {
        for (const string &nom : abandons) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    // Affiche les corrections à faire le jour même.
    cout << "JOUR_MEME";

    if (jourMeme.empty()) {
        cout << " AUCUN";
    } else {
        for (const Correction &correction : jourMeme) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    // Affiche les autres corrections dans leur ordre de priorité.
    cout << "ENSUITE";

    if (ensuite.empty()) {
        cout << " AUCUN";
    } else {
        for (const Correction &correction : ensuite) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    return 0;
}