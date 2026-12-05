#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string motTexture;
    int largeur, hauteur;

    // Lire les dimensions de la texture.
    cin >> motTexture >> largeur >> hauteur;

    // Lire les pixels de la texture originale.
    vector<vector<int>> texture(hauteur, vector<int>(largeur));

    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    // Traiter chaque test indépendamment.
    for (int t = 0; t < k; ++t) {
        string nom, flip;
        cin >> nom >> flip;

        // Lire l'image réellement obtenue par le moteur.
        vector<vector<int>> obtenu(hauteur, vector<int>(largeur));

        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                cin >> obtenu[y][x];
            }
        }

        bool retourneX = (flip == "X" || flip == "XY");
        bool retourneY = (flip == "Y" || flip == "XY");

        int pixelX = -1;
        int pixelY = -1;
        int valeurAttendue = 0;

        int differences = 0;

        // Construire l'image attendue et chercher le premier pixel distinctif.
        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                int sourceX = retourneX ? largeur - 1 - x : x;
                int sourceY = retourneY ? hauteur - 1 - y : y;

                int attendu = texture[sourceY][sourceX];

                // Le pixel distinctif compare l'attendu à la texture originale.
                if (pixelX == -1 && attendu != texture[y][x]) {
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendu;
                }

                // Compter toutes les différences avec l'image attendue.
                if (obtenu[y][x] != attendu) {
                    ++differences;
                }
            }
        }

        // Une texture symétrique ne permet pas de distinguer le retournement.
        if (pixelX == -1) {
            cout << nom << " AVEUGLE\n";
            ++aveugles;
        } else if (differences == 0) {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " OK\n";
        } else {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " ECHEC " << differences << '\n';

            ++echecs;
        }
    }

    // Afficher le bilan final.
    cout << "AVEUGLES " << aveugles << '\n';
    cout << "ECHECS " << echecs << '\n';

    return 0;
}