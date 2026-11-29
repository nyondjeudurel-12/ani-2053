#pragma once

#include "NKContainers/String/NkString.h"
#include "NKCore/NkTypes.h"

namespace nkref
{
    class NkRefAutosaveModif
    {
    public:
        // Construit le composant avec un intervalle de 60 secondes par défaut.
        explicit NkRefAutosaveModif(nkentseu::float32 interval = 60.0f)
            : mInterval(interval > 0.0f ? interval : 0.0f),
              mElapsed(0.0f),
              mChanged(false)
        {
        }

        // Indique une modification et redémarre le compteur.
        void Touch()
        {
            mChanged = true;
            mElapsed = 0.0f;
        }

        // Avance le temps et indique si une sauvegarde est nécessaire.
        bool Tick(nkentseu::float32 dt)
        {
            // Un temps négatif ne doit pas faire reculer le compteur.
            if (dt < 0.0f)
            {
                return false;
            }

            mElapsed += dt;

            return mChanged && mElapsed >= mInterval;
        }

        // Confirme la sauvegarde et remet le composant à jour.
        void Saved()
        {
            mChanged = false;
            mElapsed = 0.0f;
        }

        // Construit le chemin de sauvegarde automatique.
        static nkentseu::NkString BackupPath(
            const nkentseu::NkString &documentPath)
        {
            nkentseu::NkString backupPath;

            if (documentPath.Empty())
            {
                backupPath.Append("planche-sans-nom.nkref");
            }
            else
            {
                backupPath.Append(documentPath);
            }

            // Le suffixe distingue toujours la sauvegarde du document.
            backupPath.Append(".auto");

            return backupPath;
        }

    private:
        nkentseu::float32 mInterval;
        nkentseu::float32 mElapsed;
        bool mChanged;
    };
}