#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
private:
    struct Snapshot {
        NkVector<NkRefItem> items;
        int32 active = -1;
        uint32 geste = 0;
    };

    NkVector<Snapshot> annulations;
    NkVector<Snapshot> retablissements;
    uint32 gesteCourant = 0;
    uint32 profondeurMax = 50;

    // Enregistre une copie de l'état actuel.
    void Enregistrer(const NkRefBoard& planche, uint32 geste) {
        Snapshot s;
        s.items = planche.items;
        s.active = planche.active;
        s.geste = geste;
        annulations.PushBack(s);

        // Limite le nombre d'états conservés.
        if (annulations.Size() > profondeurMax)
            annulations.RemoveAt(0);

        retablissements.Clear();
    }

public:
    explicit NkRefHistorique(uint32 profondeur = 50)
        : profondeurMax(profondeur) {}

    void Avant(const NkRefBoard& planche, uint32 geste) {
        // Un même geste ne doit créer qu'un seul instantané.
        if (geste != 0 && geste == gesteCourant)
            return;

        Enregistrer(planche, geste);
        gesteCourant = geste;
    }

    void FinDuGeste() {
        gesteCourant = 0;
    }

    bool PeutAnnuler() const {
        return annulations.Size() > 0;
    }

    bool PeutRefaire() const {
        return retablissements.Size() > 0;
    }

    void Annuler(NkRefBoard& planche) {
        if (!PeutAnnuler())
            return;

        Snapshot actuel;
        actuel.items = planche.items;
        actuel.active = planche.active;
        retablissements.PushBack(actuel);

        Snapshot precedent = annulations.Back();
        annulations.PopBack();

        planche.items = precedent.items;
        planche.active = precedent.active;
        FinDuGeste();
    }

    void Refaire(NkRefBoard& planche) {
        if (!PeutRefaire())
            return;

        Snapshot actuel;
        actuel.items = planche.items;
        actuel.active = planche.active;
        annulations.PushBack(actuel);

        Snapshot suivant = retablissements.Back();
        retablissements.PopBack();

        planche.items = suivant.items;
        planche.active = suivant.active;
        FinDuGeste();
    }

    void Vider() {
        annulations.Clear();
        retablissements.Clear();
        FinDuGeste();
    }
};

}