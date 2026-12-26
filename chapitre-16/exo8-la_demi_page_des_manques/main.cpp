#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cctype>

using namespace std;

// Décode un caractère UTF-8 et avance la position.
unsigned int lireCodepoint(const string &texte, size_t &position) {
    unsigned char c = static_cast<unsigned char>(texte[position]);

    if (c < 0x80) {
        ++position;
        return c;
    }

    if ((c & 0xE0) == 0xC0 && position + 1 < texte.size()) {
        unsigned int resultat = (c & 0x1F) << 6;
        resultat |= static_cast<unsigned char>(texte[position + 1]) & 0x3F;
        position += 2;
        return resultat;
    }

    if ((c & 0xF0) == 0xE0 && position + 2 < texte.size()) {
        unsigned int resultat = (c & 0x0F) << 12;
        resultat |= (static_cast<unsigned char>(texte[position + 1]) & 0x3F) << 6;
        resultat |= static_cast<unsigned char>(texte[position + 2]) & 0x3F;
        position += 3;
        return resultat;
    }

    if ((c & 0xF8) == 0xF0 && position + 3 < texte.size()) {
        unsigned int resultat = (c & 0x07) << 18;
        resultat |= (static_cast<unsigned char>(texte[position + 1]) & 0x3F) << 12;
        resultat |= (static_cast<unsigned char>(texte[position + 2]) & 0x3F) << 6;
        resultat |= static_cast<unsigned char>(texte[position + 3]) & 0x3F;
        position += 4;
        return resultat;
    }

    // Un octet invalide est traité comme un séparateur.
    ++position;
    return 0;
}

// Reconnaît les lettres, y compris les lettres accentuées.
bool estLettre(unsigned int c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= 0x00C0 && c <= 0x02AF) ||
           (c >= 0x1E00 && c <= 0x1EFF);
}

// Reconnaît les chiffres.
bool estChiffre(unsigned int c) {
    return c >= '0' && c <= '9';
}

// Reconnaît les espaces Unicode courants.
bool estEspace(unsigned int c) {
    return c == 0x20 || (c >= 0x09 && c <= 0x0D) ||
           c == 0x00A0 || c == 0x1680 ||
           (c >= 0x2000 && c <= 0x200A) ||
           c == 0x2028 || c == 0x2029 ||
           c == 0x202F || c == 0x205F ||
           c == 0x3000;
}

// Vérifie si une ligne est vide ou ne contient que des espaces.
bool ligneVide(const string &ligne) {
    size_t position = 0;

    while (position < ligne.size()) {
        unsigned int c = lireCodepoint(ligne, position);

        if (!estEspace(c)) {
            return false;
        }
    }

    return true;
}

// Découpe une ligne en mots et met les lettres ASCII en minuscules.
vector<string> decouperMots(const string &ligne) {
    vector<string> mots;
    string mot;
    size_t position = 0;

    while (position < ligne.size()) {
        size_t debut = position;
        unsigned int c = lireCodepoint(ligne, position);

        if (estLettre(c) || estChiffre(c)) {
            mot += ligne.substr(debut, position - debut);

            // Seules les lettres ASCII A à Z sont converties.
            if (c >= 'A' && c <= 'Z') {
                mot.back() = static_cast<char>(c - 'A' + 'a');
            }
        } else if (!mot.empty()) {
            mots.push_back(mot);
            mot.clear();
        }
    }

    if (!mot.empty()) {
        mots.push_back(mot);
    }

    return mots;
}

// Vérifie si un mot est une année commençant par 20.
bool estAnnee(const string &mot) {
    if (mot.size() != 4 || mot[0] != '2' || mot[1] != '0') {
        return false;
    }

    return mot[2] >= '0' && mot[2] <= '9' &&
           mot[3] >= '0' && mot[3] <= '9';
}

int main() {
    const unordered_set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    const unordered_set<string> promesses = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    const unordered_set<string> jargon = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler",
        "pointeur", "mémoire", "bibliothèque", "shader"
    };

    string ligne;
    int nombreLignes = 0;
    int nombreExcuses = 0;
    int nombrePromesses = 0;
    int nombreJargons = 0;

    // Lit le texte jusqu'à la fin de l'entrée.
    while (getline(cin, ligne)) {
        if (ligneVide(ligne)) {
            continue;
        }

        ++nombreLignes;

        vector<string> mots = decouperMots(ligne);

        bool aExcuse = false;
        bool aPromesse = false;
        bool aJargon = false;

        // Analyse chaque mot entier de la ligne.
        for (const string &mot : mots) {
            if (excuses.find(mot) != excuses.end()) {
                aExcuse = true;
            }

            if (promesses.find(mot) != promesses.end() || estAnnee(mot)) {
                aPromesse = true;
            }

            if (jargon.find(mot) != jargon.end()) {
                aJargon = true;
            }
        }

        // Affiche les fautes dans l'ordre demandé.
        cout << nombreLignes;

        if (!aExcuse && !aPromesse && !aJargon) {
            cout << " OK";
        } else {
            if (aExcuse) {
                cout << " EXCUSE";
                ++nombreExcuses;
            }

            if (aPromesse) {
                cout << " PROMESSE";
                ++nombrePromesses;
            }

            if (aJargon) {
                cout << " JARGON";
                ++nombreJargons;
            }
        }

        cout << '\n';
    }

    // Affiche toujours les six lignes de bilan.
    cout << "LIGNES " << nombreLignes << '\n';
    cout << "EXCUSES " << nombreExcuses << '\n';
    cout << "PROMESSES " << nombrePromesses << '\n';
    cout << "JARGONS " << nombreJargons << '\n';

    bool tropLong = nombreLignes > 20;
    cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n';

    string verdict;

    if (nombreLignes == 0) {
        verdict = "VIDE";
    } else if (nombreExcuses == 0 &&
               nombrePromesses == 0 &&
               nombreJargons == 0 &&
               !tropLong) {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }

    cout << "VERDICT " << verdict << '\n';

    return 0;
}