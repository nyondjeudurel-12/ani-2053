#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

struct Fichier {
    string chemin;
    long long lignes;
};

// Vérifie si un fichier existe à un chemin exact.
bool existeFichier(
    const vector<Fichier>& fichiers,
    const string& chemin
) {
    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == chemin) {
            return true;
        }
    }

    return false;
}

// Récupère le nombre de lignes d'un fichier à la racine.
long long lignesFichier(
    const vector<Fichier>& fichiers,
    const string& nom
) {
    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == nom) {
            return fichier.lignes;
        }
    }

    return -1;
}

// Vérifie si un chemin contient un dossier nommé src.
bool contientDossierSrc(const string& chemin) {
    size_t debut = 0;

    while (debut < chemin.size()) {
        size_t fin = chemin.find('/', debut);

        if (fin == string::npos) {
            fin = chemin.size();
        }

        if (chemin.substr(debut, fin - debut) == "src") {
            return true;
        }

        debut = fin + 1;
    }

    return false;
}

// Vérifie les extensions de fichiers sources.
bool estSource(const string& chemin) {
    size_t position = chemin.find_last_of('/');

    string nom = chemin.substr(
        position == string::npos ? 0 : position + 1
    );

    size_t point = nom.find_last_of('.');

    if (point != string::npos) {
        string extension = nom.substr(point);

        if (extension == ".cpp" ||
            extension == ".h" ||
            extension == ".hpp" ||
            extension == ".inl") {
            return true;
        }
    }

    return contientDossierSrc(chemin);
}

// Vérifie si un nom contient une sous-chaîne.
bool contient(const string& texte, const string& recherche) {
    return texte.find(recherche) != string::npos;
}

int main() {
    int n;

    if (!(cin >> n)) {
        return 0;
    }

    vector<Fichier> fichiers;

    // Lit les fichiers présents dans le dossier.
    for (int i = 0; i < n; ++i) {
        Fichier fichier;

        cin >> fichier.chemin >> fichier.lignes;

        fichiers.push_back(fichier);
    }

    int m;
    cin >> m;

    vector<string> besoins;

    // Lit les fichiers nécessaires au fonctionnement.
    for (int i = 0; i < m; ++i) {
        string chemin;
        cin >> chemin;

        besoins.push_back(chemin);
    }

    // Recherche le premier exécutable à la racine.
    string programme = "";
    bool programmeDouteux = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.find('/') == string::npos &&
            fichier.chemin.size() >= 4 &&
            fichier.chemin.substr(
                fichier.chemin.size() - 4
            ) == ".exe") {

            programme = fichier.chemin;

            programmeDouteux =
                programme == "a.exe" ||
                contient(programme, "debug") ||
                contient(programme, "DEBUG") ||
                contient(programme, "Debug") ||
                contient(programme, "dEbUg") ||
                contient(programme, "DeBuG") ||
                contient(programme, "deBug") ||
                contient(programme, "DEbug") ||
                contient(programme, "debuG");

            break;
        }
    }

    bool programmeOK = false;

    if (programme.empty()) {
        cout << "PROGRAMME MANQUE\n";
    }
    else if (programmeDouteux) {
        cout << "PROGRAMME DOUTEUX " << programme << '\n';
    }
    else {
        cout << "PROGRAMME OK " << programme << '\n';
        programmeOK = true;
    }

    // Vérifie les besoins dans leur ordre d'apparition.
    vector<string> absents;

    for (const string& besoin : besoins) {
        if (!existeFichier(fichiers, besoin)) {
            absents.push_back(besoin);
        }
    }

    bool besoinsOK = absents.empty();

    if (besoinsOK) {
        cout << "BESOINS OK\n";
    }
    else {
        cout << "BESOINS MANQUE";

        for (const string& absent : absents) {
            cout << " " << absent;
        }

        cout << '\n';
    }

    // Vérifie la présence d'un exemple.
    bool exempleOK = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.rfind("exemples/", 0) == 0) {
            string nom = fichier.chemin.substr(9);

            if (!nom.empty()) {
                exempleOK = true;
                break;
            }
        }
    }

    cout << "EXEMPLE "
         << (exempleOK ? "OK" : "MANQUE") << '\n';

    // Vérifie le mode d'emploi.
    long long lignesNotice = lignesFichier(
        fichiers,
        "LISEZMOI.txt"
    );

    bool modeEmploiOK = false;

    if (lignesNotice == -1 || lignesNotice == 0) {
        cout << "MODE_D_EMPLOI MANQUE\n";
    }
    else if (lignesNotice > 11) {
        cout << "MODE_D_EMPLOI TROP_LONG\n";
    }
    else {
        cout << "MODE_D_EMPLOI OK\n";
        modeEmploiOK = true;
    }

    // Vérifie MANQUES.txt.
    long long lignesManques = lignesFichier(
        fichiers,
        "MANQUES.txt"
    );

    bool manquesOK = lignesManques > 0;

    cout << "MANQUES "
         << (manquesOK ? "OK" : "MANQUE") << '\n';

    // Vérifie CONTACT.txt.
    long long lignesContact = lignesFichier(
        fichiers,
        "CONTACT.txt"
    );

    bool contactOK = lignesContact > 0;

    cout << "CONTACT "
         << (contactOK ? "OK" : "MANQUE") << '\n';

    // Recherche les sources dans l'ordre de l'entrée.
    vector<string> sources;

    for (const Fichier& fichier : fichiers) {
        if (estSource(fichier.chemin)) {
            sources.push_back(fichier.chemin);
        }
    }

    cout << "SOURCES " << sources.size() << '\n';

    cout << "A_RETIRER";

    if (sources.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& source : sources) {
            cout << " " << source;
        }
    }

    cout << '\n';

    // Détermine si le dossier peut être livré.
    bool livrable =
        programmeOK &&
        besoinsOK &&
        exempleOK &&
        modeEmploiOK &&
        manquesOK &&
        contactOK &&
        sources.empty();

    cout << "VERDICT "
         << (livrable ? "LIVRABLE" : "A_REPRENDRE")
         << '\n';

    return 0;
}