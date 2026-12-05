#include <iostream>
#include <string>

using namespace std;

int main() {
    string moteur;
    string correction;

    // Lire le mode de fonctionnement du moteur.
    cin >> moteur >> correction;

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    // Traiter chaque sprite indépendamment.
    for (int i = 0; i < n; ++i) {
        string nom;
        int x, y, w, h;
        int fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // Coordonnées sans retournement.
        int u0 = x;
        int v0 = y;
        int u1 = x + w;
        int v1 = y + h;

        // Le témoin attend les coordonnées après retournement.
        int attenduU0 = fx ? x + w : x;
        int attenduU1 = fx ? x : x + w;
        int attenduV0 = fy ? y + h : y;
        int attenduV1 = fy ? y : y + h;

        string verdict;

        // Un sprite sans retournement ne peut rien prouver.
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else {
            // Le moteur applique la correction ou ignore les retournements.
            if (correction == "AVEC_CORRECTION") {
                u0 = attenduU0;
                v0 = attenduV0;
                u1 = attenduU1;
                v1 = attenduV1;
            }

            // Comparer les coordonnées données à celles attendues.
            if (u0 == attenduU0 && v0 == attenduV0 &&
                u1 == attenduU1 && v1 == attenduV1) {
                verdict = "OK";
            } else {
                verdict = "ECHEC";
                ++echecs;
            }
        }

        cout << nom << " "
             << u0 << " " << v0 << " "
             << u1 << " " << v1 << " "
             << verdict << '\n';
    }

    // Afficher le bilan, même lorsqu'il n'y a aucun sprite.
    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';
    cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}