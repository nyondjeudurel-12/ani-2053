#include <cstdio>
#include <cmath>
#include "NkRenderer2DTypes.h"

using namespace nkentseu::renderer;

// Résultats de la mesure d'une projection.
struct Resultat
{
    float ecartMax;
    int pointsExacts;
    int total;
};

// Mesurer la projection réelle sur tous les points du viewport.
Resultat mesurer(const NkView2D& vue, int largeur, int hauteur)
{
    float matrice[16];
    vue.ToProjectionMatrix(matrice);

    Resultat resultat = {0.0f, 0, 0};

    // Parcourir tous les points, bords compris.
    for (int y = 0; y <= hauteur; ++y)
    {
        for (int x = 0; x <= largeur; ++x)
        {
            const float xf = static_cast<float>(x);
            const float yf = static_cast<float>(y);

            // Première étape : projection en coordonnées normalisées.
            const float nx = matrice[0] * xf
                           + matrice[4] * yf
                           + matrice[12];

            const float ny = matrice[1] * xf
                           + matrice[5] * yf
                           + matrice[13];

            // Deuxième étape : passage aux coordonnées du viewport.
            const float px = (nx + 1.0f) * 0.5f
                           * static_cast<float>(largeur);

            const float py = (1.0f - ny) * 0.5f
                           * static_cast<float>(hauteur);

            const float erreurX = std::fabs(px - xf);
            const float erreurY = std::fabs(py - yf);

            const float ecart = erreurX > erreurY
                              ? erreurX : erreurY;

            if (ecart > resultat.ecartMax)
            {
                resultat.ecartMax = ecart;
            }

            if (ecart == 0.0f)
            {
                ++resultat.pointsExacts;
            }

            ++resultat.total;
        }
    }

    return resultat;
}

int main()
{
    const int tailles[][2] = {
        {800, 600},
        {1280, 720},
        {1920, 1080},
        {333, 217}
    };

    bool tousPassent = true;

    // Tester les quatre tailles avec une vue par défaut adaptée.
    for (const auto& taille : tailles)
    {
        const int largeur = taille[0];
        const int hauteur = taille[1];

        NkView2D vue;
        vue.center = {
            static_cast<float>(largeur) * 0.5f,
            static_cast<float>(hauteur) * 0.5f
        };
        vue.size = {
            static_cast<float>(largeur),
            static_cast<float>(hauteur)
        };

        const Resultat resultat = mesurer(vue, largeur, hauteur);
        const bool ok = resultat.ecartMax < 0.001f;

        if (!ok)
        {
            tousPassent = false;
        }

        std::printf(
            "identite %dx%d : ecart max %.9g pixel, %d exacts sur %d %s\n",
            largeur,
            hauteur,
            resultat.ecartMax,
            resultat.pointsExacts,
            resultat.total,
            ok ? "OK" : "ECHEC"
        );
    }

    // Témoin : une vue deux fois plus zoomée doit modifier la projection.
    NkView2D vueZoomee;
    vueZoomee.center = {400.0f, 300.0f};
    vueZoomee.size = {400.0f, 300.0f};

    const Resultat temoin = mesurer(vueZoomee, 800, 600);
    const bool temoinOk = temoin.ecartMax > 1.0f;

    if (!temoinOk)
    {
        tousPassent = false;
    }

    std::printf(
        "temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
        temoin.ecartMax,
        temoinOk ? "OK" : "ECHEC"
    );

    if (tousPassent)
    {
        std::printf("TOUS LES TESTS PASSENT\n");
    }

    return tousPassent ? 0 : 1;
}