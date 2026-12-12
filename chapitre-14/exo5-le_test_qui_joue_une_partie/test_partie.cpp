#include "Dames/NkDamesRegles.h"
#include "NKCore/Text/NkSortie.h"
using namespace nkentseu;
using namespace nkentseu::jeux;
// Joue une partie en choisissant toujours le premier coup lÃ©gal.
bool JouerPartie(int32 &tours, int32 &blancs, int32 &noirs, NkDamesCamp &gagnant) {
    NkDamesPartie partie;
    tours = 0;
    while (!partie.EstTerminee(gagnant)) {
        if (tours >= 1000) return false;
        NkVector<NkDamesCoup> coups;
        partie.CoupsLegaux(coups);
        if (coups.Empty() || !partie.Jouer(coups[0])) return false;
        ++tours;
    }
    NkVector<NkDamesCoup> fin;
    partie.CoupsLegaux(fin);
    blancs = partie.CompterPieces(NkDamesCamp::NK_BLANC);
    noirs = partie.CompterPieces(NkDamesCamp::NK_NOIR);
    return fin.Empty() && gagnant != partie.Trait();
}
int main() {
    int32 tours, blancs, noirs, tours2, b2, n2;
    NkDamesCamp gagnant, gagnant2;
    if (!JouerPartie(tours, blancs, noirs, gagnant)) {
        NkPrintfSortie("partie : ECHEC\n");
        return 1;
    }
    NkPrintfSortie("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s OK\n",
        tours, blancs, noirs, gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR");
    if (!JouerPartie(tours2, b2, n2, gagnant2) || tours != tours2) {
        NkPrintfSortie("rejouee : differente ECHEC\n");
        return 1;
    }
    NkPrintfSortie("rejouee : identique OK\n");
    NkPrintfSortie("TOUS LES TESTS PASSENT\n");
    return 0;
}
