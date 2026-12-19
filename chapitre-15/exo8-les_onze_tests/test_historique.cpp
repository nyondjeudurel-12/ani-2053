#include "NkRefHistorique.h"
#include <cstdio>

using namespace nkref;

// Vérifie une condition et affiche le résultat.
bool Verifier(bool condition, int numero) {
    std::printf("TEST %02d : %s\n", numero, condition ? "OK" : "ECHEC");
    return condition;
}

int main() {
    NkRefBoard planche;
    NkRefHistorique historique;
    bool tous = true;

    // Test 1 : aucune annulation au départ.
    tous &= Verifier(!historique.PeutAnnuler(), 1);

    // Prépare deux éléments.
    planche.AddItem({0, 0}, 100, 100, "image1");
    planche.AddItem({10, 10}, 100, 100, "image2");

    // Test 2 : mémorise l'état avant suppression.
    historique.Avant(planche, 1);
    planche.Select(0, false);
    NkVector<int32> supprimes;
    planche.RemoveSelected(supprimes);
    historique.FinDuGeste();
    tous &= Verifier(planche.items.Size() == 1, 2);

    // Test 3 : annule la suppression.
    historique.Annuler(planche);
    tous &= Verifier(planche.items.Size() == 2, 3);

    // Test 4 : rétablit la suppression.
    historique.Refaire(planche);
    tous &= Verifier(planche.items.Size() == 1, 4);

    // Test 5 : vérifie qu'une annulation crée un futur.
    historique.Annuler(planche);
    tous &= Verifier(historique.PeutRefaire(), 5);

    // Test 6 : une nouvelle action efface le futur.
    historique.Avant(planche, 2);
    planche.items[0].pos.x += 5;
    historique.FinDuGeste();
    tous &= Verifier(!historique.PeutRefaire(), 6);

    // Test 7 : cent déplacements forment un seul geste.
    NkRefBoard glissement;
    glissement.AddItem({0, 0}, 100, 100, "image");
    NkRefHistorique histGlissement;
    histGlissement.Avant(glissement, 10);

    for (int i = 0; i < 100; ++i)
        glissement.items[0].pos.x += 1;

    histGlissement.FinDuGeste();
    histGlissement.Annuler(glissement);
    tous &= Verifier(glissement.items[0].pos.x == 0, 7);

    // Test 8 : la position initiale est restaurée.
    tous &= Verifier(glissement.items[0].pos.y == 0, 8);

    // Test 9 : deux gestes nécessitent deux annulations.
    NkRefHistorique histDeux;
    NkRefBoard deux;
    deux.AddItem({0, 0}, 100, 100, "image");

    histDeux.Avant(deux, 20);
    deux.items[0].pos.x = 10;
    histDeux.FinDuGeste();

    histDeux.Avant(deux, 21);
    deux.items[0].pos.x = 20;
    histDeux.FinDuGeste();

    histDeux.Annuler(deux);
    histDeux.Annuler(deux);
    tous &= Verifier(deux.items[0].pos.x == 0, 9);

    // Test 10 : la profondeur maximale est respectée.
    NkRefHistorique limite(3);
    NkRefBoard petite;
    petite.AddItem({0, 0}, 100, 100, "image");

    for (uint32 i = 1; i <= 5; ++i) {
        limite.Avant(petite, i);
        petite.items[0].pos.x += 1;
        limite.FinDuGeste();
    }

    int compteur = 0;
    while (limite.PeutAnnuler()) {
        limite.Annuler(petite);
        ++compteur;
    }
    tous &= Verifier(compteur == 3, 10);

    // Test 11 : annuler puis refaire restaure exactement la position.
    NkRefHistorique allerRetour;
    NkRefBoard retour;
    retour.AddItem({0, 0}, 100, 100, "image");

    allerRetour.Avant(retour, 30);
    retour.items[0].pos.x = 42;
    allerRetour.FinDuGeste();
    allerRetour.Annuler(retour);
    allerRetour.Refaire(retour);

    tous &= Verifier(retour.items[0].pos.x == 42, 11);

    std::printf("%s\n", tous ? "TOUS LES TESTS PASSENT" : "ECHEC");
    return tous ? 0 : 1;
}