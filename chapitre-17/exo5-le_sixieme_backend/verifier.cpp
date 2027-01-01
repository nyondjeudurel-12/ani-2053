// Vérification que le squelette implémente toute l'interface.
#include "squelette.h"

int main() {
    // Si une méthode virtuelle pure manque, cette instanciation échoue.
    nkentseu::renderer::NkMetalRenderer2DSkeleton renderer;

    (void)renderer;
    return 0;
}