#include <iostream>
#include "NkRefAutosave.h"

using nkref::NkRefAutosave;
using nkentseu::NkString;

// Affiche le résultat d'un test.
void AfficherTest(int numero, const char *description, bool resultat)
{
    std::cout << numero << ". " << description << " "
              << (resultat ? "OK" : "ECHEC") << '\n';
}

int main()
{
    int reussis = 0;

    // Test 1 : une planche sans modification ne doit pas être sauvegardée.
    {
        NkRefAutosave autosave;
        bool resultat = !autosave.Tick(3600.0f);

        AfficherTest(1, "Aucune modification", resultat);
        reussis += resultat;
    }

    // Test 2 : une modification ne déclenche pas une sauvegarde trop tôt.
    {
        NkRefAutosave autosave;
        autosave.Touch();

        bool resultat = !autosave.Tick(30.0f);

        AfficherTest(2, "Pas de sauvegarde avant intervalle", resultat);
        reussis += resultat;
    }

    // Test 3 : une sauvegarde devient nécessaire à l'intervalle exact.
    {
        NkRefAutosave autosave;
        autosave.Touch();

        bool resultat = autosave.Tick(60.0f);

        AfficherTest(3, "Sauvegarde a l'intervalle", resultat);
        reussis += resultat;
    }

    // Test 4 : après sauvegarde, aucune répétition sans modification.
    {
        NkRefAutosave autosave;
        autosave.Touch();
        autosave.Tick(60.0f);
        autosave.Saved();

        bool resultat = !autosave.Tick(60.0f);

        AfficherTest(4, "Pas de repetition sans modification", resultat);
        reussis += resultat;
    }

    // Test 5 : après une longue attente, une modification est sauvegardée immédiatement.
    {
        NkRefAutosave autosave;
        autosave.Tick(120.0f);
        autosave.Touch();

        bool resultat = autosave.Tick(0.0f);

        AfficherTest(5, "Modification apres longue attente", resultat);
        reussis += resultat;
    }

    // Test 6 : Saved annule une sauvegarde en attente.
    {
        NkRefAutosave autosave;
        autosave.Touch();
        autosave.Tick(60.0f);
        autosave.Saved();

        bool resultat = !autosave.Tick(0.0f);

        AfficherTest(6, "Saved annule la sauvegarde en attente", resultat);
        reussis += resultat;
    }

    // Test 7 : le chemin de sauvegarde ne doit pas être celui du document.
    {
        NkString document("projet.nkref");
        NkString backup = NkRefAutosave::BackupPath(document);

        bool resultat = backup.CStr() != nullptr
                     && std::string(backup.CStr()) != document.CStr();

        AfficherTest(7, "Sauvegarde differente du document", resultat);
        reussis += resultat;
    }

    // Test 8 : le chemin de sauvegarde commence par celui du document.
    {
        NkString document("projets/ecole.nkref");
        NkString backup = NkRefAutosave::BackupPath(document);

        std::string chemin(backup.CStr());
        std::string original(document.CStr());

        bool resultat = chemin.compare(0, original.size(), original) == 0;

        AfficherTest(8, "Sauvegarde a cote du document", resultat);
        reussis += resultat;
    }

    // Test 9 : une planche sans nom possède quand même un chemin de sauvegarde.
    {
        NkString document;
        NkString backup = NkRefAutosave::BackupPath(document);

        bool resultat =
            std::string(backup.CStr()) == "planche-sans-nom.nkref.auto";

        AfficherTest(9, "Sauvegarde d'une planche sans nom", resultat);
        reussis += resultat;
    }

    // Test 10 : un temps négatif ne doit pas avancer le compteur.
    {
        NkRefAutosave autosave(10.0f);
        autosave.Touch();

        autosave.Tick(-5.0f);

        bool resultat = !autosave.Tick(9.0f)
                     && autosave.Tick(1.0f);

        AfficherTest(10, "Un temps negatif est ignore", resultat);
        reussis += resultat;
    }

    std::cout << '\n';

    if (reussis == 10)
    {
        std::cout << "TOUS LES TESTS PASSENT\n";
    }
    else
    {
        std::cout << reussis << "/10 TESTS PASSENT\n";
    }

    return reussis == 10 ? 0 : 1;
}