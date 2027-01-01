#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

// Représente un programme témoin.
struct Temoin
{
    string classe;
    string propriete;
    int lignes;
    int controle;
    int diff;
    int diff2;
};

// Détermine le verdict d'un témoin selon les règles imposées.
string determinerVerdict(
    const Temoin& temoin,
    bool classeDejaUtilisee)
{
    // Une classe ne peut avoir qu'un témoin dans la série.
    if (classeDejaUtilisee)
        return "HORS_SERIE";

    // Un programme de plus de 50 lignes est trop long.
    if (temoin.lignes > 50)
        return "TROP_LONG";

    // Le contrôle doit montrer un effet connu.
    if (temoin.controle == 0)
        return "TEMOIN_A_REVOIR";

    // La propriété produit une différence visible.
    if (temoin.diff > 0)
        return "AGIT";

    // Aucun second témoin n'a été fourni.
    if (temoin.diff2 == -1)
        return "A_CONFIRMER";

    // Le second témoin montre un effet.
    if (temoin.diff2 > 0)
        return "SELON_LE_CAS";

    // Les deux témoins ne montrent aucun effet.
    return "NEGATIF_CONFIRME";
}

int main()
{
    int n = 0;

    if (!(cin >> n))
        return 0;

    unordered_set<string> classesUtilisees;

    int serie = 0;
    int agit = 0;
    int negatifsConfirmes = 0;
    int selonLeCas = 0;
    int aReprendre = 0;

    // Lecture et analyse des témoins.
    for (int i = 0; i < n; ++i)
    {
        Temoin temoin;

        cin >> temoin.classe
            >> temoin.propriete
            >> temoin.lignes
            >> temoin.controle
            >> temoin.diff;

        string valeurDiff2;
        cin >> valeurDiff2;

        // Le symbole '-' signifie qu'il n'existe pas de second témoin.
        if (valeurDiff2 == "-")
            temoin.diff2 = -1;
        else
            temoin.diff2 = stoi(valeurDiff2);

        // Vérifie si la classe a déjà été rencontrée.
        bool dejaUtilisee =
            classesUtilisees.find(temoin.classe)
            != classesUtilisees.end();

        string verdict =
            determinerVerdict(temoin, dejaUtilisee);

        // Affichage immédiat dans l'ordre de l'entrée.
        cout << temoin.classe << "."
             << temoin.propriete << " "
             << verdict << '\n';

        // Une classe est considérée dès son premier témoin.
        classesUtilisees.insert(temoin.classe);

        // Les témoins hors série ne participent à aucun total.
        if (verdict == "HORS_SERIE")
            continue;

        serie++;

        if (verdict == "AGIT")
            agit++;

        if (verdict == "NEGATIF_CONFIRME")
            negatifsConfirmes++;

        if (verdict == "SELON_LE_CAS")
            selonLeCas++;

        if (verdict == "TROP_LONG" ||
            verdict == "TEMOIN_A_REVOIR" ||
            verdict == "A_CONFIRMER")
        {
            aReprendre++;
        }
    }

    // Détermination du bilan général.
    string bilan =
        (serie >= 5 && aReprendre == 0)
        ? "COMPLET"
        : "INCOMPLET";

    // Affichage des six statistiques finales.
    cout << "SERIE " << serie << '\n';
    cout << "AGIT " << agit << '\n';
    cout << "NEGATIFS_CONFIRMES " << negatifsConfirmes << '\n';
    cout << "SELON_LE_CAS " << selonLeCas << '\n';
    cout << "A_REPRENDRE " << aReprendre << '\n';
    cout << "BILAN " << bilan << '\n';

    return 0;
}
