#include "NKGraph/NkGraphDocument.h"
#include <stdio.h>

using namespace nkentseu;
using namespace nkentseu::graph;

// Valeur produite par une sortie de noeud.
struct Valeur {
    float reel;
    bool contientReel;
};

// Évalue manuellement les noeuds dans l'ordre du plan.
static void EvaluerGraphe(
    NkGraphDocument &doc,
    const NkEvalPlan &plan,
    char *affichage,
    size_t tailleAffichage)
{
    Valeur valeurs[64][16] = {};

    // Valeur initiale : 0 si aucune connexion n'alimente l'affichage.
    snprintf(affichage, tailleAffichage, "0");

    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &step = plan.steps[i];
        const NkNode *node = doc.GraphAt(step.graph).Find(step.node);

        if (!node)
            continue;

        // Le noeud addition utilise ses valeurs par défaut.
        if (node->type == NkString("addition")) {
            float a = 2.0f;
            float b = 3.0f;
            float resultat = a + b;

            int32 sortie =
                node->FindSocket("resultat", NkSocketDir::Output);

            if (sortie >= 0 && sortie < 16) {
                valeurs[i][sortie].reel = resultat;
                valeurs[i][sortie].contientReel = true;
            }
        }

        // Le noeud affichage récupère la valeur connectée.
        if (node->type == NkString("affichage")) {
            for (uint32 j = 0; j < step.inputs.Size(); ++j) {
                const NkEvalInput &input = step.inputs[j];

                if (input.srcStep == NK_EVAL_NO_SOURCE)
                    continue;

                if (input.srcStep >= i ||
                    input.srcSocket < 0 ||
                    input.srcSocket >= 16)
                    continue;

                const Valeur &source =
                    valeurs[input.srcStep][input.srcSocket];

                if (source.contientReel) {
                    // Conversion manuelle du réel en texte.
                    snprintf(
                        affichage,
                        tailleAffichage,
                        "%.0f",
                        source.reel
                    );
                }
            }
        }
    }
}

int main() {
    NkGraphDocument doc;

    // Création du graphe racine.
    uint32 root = doc.AddGraph("racine");
    doc.SetRoot(root);

    NkNodeGraph &g = doc.GraphAt(root);

    // Enregistrement des trois types.
    NkTypeId execType = g.RegisterType("exec");
    NkTypeId reelType = g.RegisterType("reel");
    NkTypeId texteType = g.RegisterType("texte");

    // Création des noeuds.
    NkNodeId evenement = g.AddNode("evenement", "Evenement");
    NkNodeId addition = g.AddNode("addition", "Addition");
    NkNodeId affichage = g.AddNode("affichage", "Affichage");

    // Déclaration des sockets.
    g.AddSocket(evenement, "apres", execType, NkSocketDir::Output);

    g.AddSocket(addition, "A", reelType, NkSocketDir::Input);
    g.AddSocket(addition, "B", reelType, NkSocketDir::Input);
    g.AddSocket(addition, "resultat", reelType, NkSocketDir::Output);

    g.AddSocket(affichage, "avant", execType, NkSocketDir::Input);
    g.AddSocket(affichage, "texte", texteType, NkSocketDir::Input);

    // Première tentative de connexion.
    NkLinkError lienExec =
        g.Connect(evenement, "apres", affichage, "avant");

    NkLinkError lienDonnees =
        g.Connect(addition, "resultat", affichage, "texte");

    printf("connexion exec : %s\n", NkLinkErrorName(lienExec));
    printf("connexion donnees : %s\n", NkLinkErrorName(lienDonnees));

    // Construction du premier plan, avant correction.
    NkEvalPlan plan;
    NkPlanError erreur = doc.BuildPlan(plan);

    printf("BuildPlan : %s\n", NkPlanErrorName(erreur));
    printf("nombre d'etapes : %u\n", plan.Size());

    if (erreur != NkPlanError::Ok)
        return 1;

    // Première évaluation : la connexion des données a échoué.
    char resultatAvant[64] = "";

    EvaluerGraphe(
        doc,
        plan,
        resultatAvant,
        sizeof(resultatAvant)
    );

    float seul = 2.0f + 3.0f;

    printf("through the graph : %s\n", resultatAvant);
    printf("the node alone : %.0f\n", seul);

    // Correction : autoriser la conversion réel vers texte.
    g.AllowConversion(reelType, texteType);

    NkLinkError lienConversion =
        g.Connect(addition, "resultat", affichage, "texte");

    printf("connexion apres conversion : %s\n",
           NkLinkErrorName(lienConversion));

    // Reconstruction du plan après correction.
    NkEvalPlan planCorrige;
    NkPlanError erreurCorrige = doc.BuildPlan(planCorrige);

    printf("BuildPlan apres correction : %s\n",
           NkPlanErrorName(erreurCorrige));

    if (erreurCorrige != NkPlanError::Ok)
        return 2;

    // Deuxième évaluation : la connexion fonctionne.
    char resultatApres[64] = "";

    EvaluerGraphe(
        doc,
        planCorrige,
        resultatApres,
        sizeof(resultatApres)
    );

    printf("after fix : %s\n", resultatApres);

    return 0;
}