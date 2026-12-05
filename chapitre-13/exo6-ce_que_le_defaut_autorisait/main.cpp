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

    string motVue, motZoom;
    int cx, cy, zoom;

    // Lire les paramètres de la caméra.
    cin >> motVue >> cx >> cy >> motZoom >> zoom;

    int n;
    cin >> n;

    int repares = 0;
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

        if (genre == "MONDE") {
            // L'appelant donne directement une position dans le monde.
            avantX = x;
            avantY = y;

            // La position voulue est sa projection.
            projeter(x, y, cx, cy, zoom, largeur, hauteur,
                     vouluX, vouluY);

        } else if (genre == "MAIN") {
            // L'appelant a déjà projeté la position.
            projeter(x, y, cx, cy, zoom, largeur, hauteur,
                     avantX, avantY);

            vouluX = avantX;
            vouluY = avantY;

        } else {
            // Un objet ECRAN doit rester à sa position fixe.
            avantX = x;
            avantY = y;

            vouluX = x;
            vouluY = y;
        }

        // Après correction, le moteur projette la position reçue.
        projeter(avantX, avantY, cx, cy, zoom, largeur, hauteur,
                 apresX, apresY);

        // Comparer les positions avant et après à la position voulue.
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

    // Afficher les statistiques finales.
    cout << "REPARES " << repares << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}