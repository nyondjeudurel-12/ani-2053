#include <cstdio>
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"

using namespace nkentseu::threading;

// Vérifie les priorités en inversant l'ordre de soumission.
void Essai(bool basseDabord) {
    NkThreadPool pool(1u);
    NkSemaphore feu(0u), pret(0u);
    int ordre[2] = {0, 0};
    int suivant = 0;

    // Le premier travailleur attend que les deux tâches soient soumises.
    pool.Enqueue([&]() {
        (void)pret.Release();
        feu.Acquire();
    });
    pret.Acquire();

    // Les deux tâches enregistrent leur ordre d'exécution.
    auto basse = [&]() { ordre[suivant++] = 1; };
    auto haute = [&]() { ordre[suivant++] = 2; };

    if (basseDabord) {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, 2);
    } else {
        pool.EnqueuePriority(haute, 2);
        pool.EnqueuePriority(basse, -2);
    }

    (void)feu.Release();
    pool.Join();

    const char* premier = ordre[0] == 1 ? "basse" : "haute";
    const char* second = ordre[1] == 1 ? "basse" : "haute";
    const bool ok = ordre[0] == 2 && ordre[1] == 1;

    std::printf("%s soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
        basseDabord ? "basse" : "haute", premier, second, ok ? "OK" : "ECHEC");
}

int main() {
    Essai(true);
    Essai(false);
    return 0;
}
