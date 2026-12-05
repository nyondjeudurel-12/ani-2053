#include <iostream>
#include <string>

using namespace std;

// Calcule la projection d'un point du monde vers l'écran.
void projeter(int x, int y, int cx, int cy, int zoom,
              int largeur, int hauteur, int &px, int &py) {
    px = (x - cx) * zoom + largeur / 2;
    py = (y - cy) * zoom + hauteur / 2;
}

int main() {
    string motFenetre;
    int largeur, hauteur;

    // Lire les dimensions de la fenêtre.
    cin >> motFenetre >> largeur >> hauteur;

    string motVue;
    string motZoom;
    int cx, cy, zoom;

    // Lire le centre de la caméra et son zoom.
    cin >> motVue >> cx >> cy >> motZoom >> zoom;

    int n;
    cin >> n;

    int repar es = 0;
    int casses = 0;
    int intacts = 0;

    // Traiter chaque objet.
    for (int i = 0; i < n; ++i) {
        string nom, genre;
        int x, y;

        cin >> nom >> genre >> x >> y;

        int avantX, avantY;
        int apresX, apresY;
        int vouluX, vouluY;

        // Déterminer la position donnée au moteur.
        if (genre == "MONDE") {
            avantX = x;
            avantY = y;

            // La position voulue est la projection du point monde.
            projeter(x, y, cx, cy, zoom, largeur, hauteur,
                     vouluX, vouluY);
        } else if (genre == "MAIN") {
            // L'appelant a déjà effectué la projection.
            projeter(x, y, cx, cy, zoom, largeur, hauteur,
                     avantX, avantY);

            vouluX = avantX;
            vouluY = avantY;
        } else {
            // Un objet ECRAN possède une position fixe souhaitée.
            avantX = x;
            avantY = y;

            vouluX = x;
            vouluY = y;
        }

        // Après la correction, le moteur projette tout ce qu'il reçoit.
        projeter(avantX, avantY, cx, cy, zoom, largeur, hauteur,
                 apresX, apresY);

        bool justeAvant = (avantX == vouluX && avantY == vouluY);
        bool justeApres = (apresX == vouluX && apresY == vouluY);

        string statut;

        if (justeAvant && justeApres) {
            statut = "INTACT";
            ++intacts;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            ++repares;
        } else {
            statut = "CASSE";
            ++casses;
        }

        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << '\n';
    }

    // Afficher le bilan final.
    cout << "REPARES " << repar es << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}