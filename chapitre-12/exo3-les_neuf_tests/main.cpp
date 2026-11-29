#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// Représente le composant de sauvegarde automatique.
struct Autosave
{
    int intervalle = 60;
    int temps = 0;
    bool change = false;

    // Fautes possibles concernant le fonctionnement.
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;

    // Signaler une modification.
    void Touch()
    {
        change = true;

        if (depuisModif)
        {
            temps = 0;
        }
    }

    // Avancer le temps et vérifier si une sauvegarde est nécessaire.
    bool Tick(int d)
    {
        // Cette faute ignore complètement les temps nuls et négatifs.
        if (zeroIgnore && d <= 0)
        {
            return false;
        }

        // Ajouter le temps selon les règles de la variante.
        if (d > 0 || (negatifCompte && d < 0))
        {
            temps += d;
        }

        // Vérifier si l'intervalle est atteint.
        bool intervalleAtteint;

        if (strict)
        {
            intervalleAtteint = temps > intervalle;
        }
        else
        {
            intervalleAtteint = temps >= intervalle;
        }

        // Vérifier si une modification existe.
        if (sansSalete)
        {
            return intervalleAtteint;
        }

        return change && intervalleAtteint;
    }

    // Signaler une sauvegarde réussie.
    void Saved()
    {
        if (!savedGardeSalete)
        {
            change = false;
        }

        if (!savedGardeTemps)
        {
            temps = 0;
        }
    }
};

// Construire le nom du fichier de secours.
string Secours(
    const string& document,
    bool secoursFixe,
    bool secoursEstDoc,
    bool sansNomVide)
{
    if (secoursFixe)
    {
        return "secours.nkref.auto";
    }

    if (secoursEstDoc)
    {
        return document;
    }

    if (document.empty() && sansNomVide)
    {
        return "";
    }

    if (document.empty())
    {
        return "planche-sans-nom.nkref.auto";
    }

    return document + ".auto";
}

// Activer les fautes correspondant à une variante.
void activerFautes(
    Autosave& a,
    const vector<string>& fautes,
    bool& secoursFixe,
    bool& secoursEstDoc,
    bool& sansNomVide)
{
    for (const string& faute : fautes)
    {
        if (faute == "SANS_SALETE")
            a.sansSalete = true;

        else if (faute == "DEPUIS_MODIF")
            a.depuisModif = true;

        else if (faute == "SAVED_GARDE_TEMPS")
            a.savedGardeTemps = true;

        else if (faute == "SAVED_GARDE_SALETE")
            a.savedGardeSalete = true;

        else if (faute == "STRICT")
            a.strict = true;

        else if (faute == "ZERO_IGNORE")
            a.zeroIgnore = true;

        else if (faute == "NEGATIF_COMPTE")
            a.negatifCompte = true;

        else if (faute == "SECOURS_FIXE")
            secoursFixe = true;

        else if (faute == "SECOURS_EST_DOC")
            secoursEstDoc = true;

        else if (faute == "SANS_NOM_VIDE")
            sansNomVide = true;
    }
}

// Exécuter les neuf tests sur une variante.
vector<int> executerTests(const vector<string>& fautes)
{
    Autosave a;

    bool secoursFixe = false;
    bool secoursEstDoc = false;
    bool sansNomVide = false;

    activerFautes(
        a,
        fautes,
        secoursFixe,
        secoursEstDoc,
        sansNomVide
    );

    vector<int> echecs;

    // TEST 1 : sans modification, aucune sauvegarde.
    {
        Autosave test = a;

        bool resultat = false;

        for (int i = 0; i < 3600; i++)
        {
            if (test.Tick(1))
            {
                resultat = true;
            }
        }

        if (resultat)
        {
            echecs.push_back(1);
        }
    }

    // TESTS 2 ET 3 : utiliser le même composant.
    {
        Autosave test = a;

        test.Touch();

        bool resultat2 = false;

        // Test 2 : 59 secondes ne doivent pas déclencher.
        for (int i = 0; i < 59; i++)
        {
            if (test.Tick(1))
            {
                resultat2 = true;
            }
        }

        if (resultat2)
        {
            echecs.push_back(2);
        }

        // Test 3 : la seconde suivante doit déclencher.
        bool resultat3 = test.Tick(1);

        if (!resultat3)
        {
            echecs.push_back(3);
        }
    }

    // TESTS 4 ET 5 : utiliser le même composant.
    {
        Autosave test = a;

        test.Touch();

        // Effectuer les 60 premiers Tick(1).
        for (int i = 0; i < 60; i++)
        {
            test.Tick(1);
        }

        // Appeler Saved() après les 60 appels.
        test.Saved();

        bool resultat4 = false;

        // Test 4 : les 120 appels suivants ne doivent rien déclencher.
        for (int i = 0; i < 120; i++)
        {
            if (test.Tick(1))
            {
                resultat4 = true;
            }
        }

        if (resultat4)
        {
            echecs.push_back(4);
        }

        // Test 5 : une nouvelle modification doit être détectée
        // même avec un Tick(0).
        test.Touch();

        bool resultat5 = test.Tick(0);

        if (!resultat5)
        {
            echecs.push_back(5);
        }
    }

    // TEST 6 : Saved() doit effacer le drapeau de modification.
    {
        Autosave test = a;

        test.intervalle = 10;

        test.Touch();
        test.Saved();

        bool resultat6 = false;

        for (int i = 0; i < 100; i++)
        {
            if (test.Tick(1))
            {
                resultat6 = true;
            }
        }

        if (resultat6)
        {
            echecs.push_back(6);
        }
    }

    // TEST 7 ET 8 : vérifier le nom du secours.
    {
        const string document =
            "D:/planches/personnages.nkref";

        string nom = Secours(
            document,
            secoursFixe,
            secoursEstDoc,
            sansNomVide
        );

        // Test 7 : le secours ne doit pas être le document original.
        if (nom == document)
        {
            echecs.push_back(7);
        }

        // Test 8 : le secours doit commencer par le chemin original.
        if (nom.find(document) != 0)
        {
            echecs.push_back(8);
        }
    }

    // TEST 9 : un document sans nom doit avoir un secours valide.
    {
        string nom = Secours(
            "",
            secoursFixe,
            secoursEstDoc,
            sansNomVide
        );

        if (nom.empty())
        {
            echecs.push_back(9);
        }
    }

    return echecs;
}

int main()
{
    string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    vector<string> angleMort;

    // Lire les variantes ligne par ligne.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        istringstream flux(ligne);

        string nom;
        flux >> nom;

        vector<string> fautes;
        string faute;

        // Récupérer toutes les fautes de la variante.
        while (flux >> faute)
        {
            if (faute != "AUCUN")
            {
                fautes.push_back(faute);
            }
        }

        // Exécuter les neuf tests.
        vector<int> resultats = executerTests(fautes);

        if (resultats.empty())
        {
            cout << nom << " PASSE\n";

            if (!fautes.empty())
            {
                nonDetectes++;
                angleMort.push_back(nom);
            }
        }
        else
        {
            cout << nom << " ECHOUE";

            for (int numero : resultats)
            {
                cout << " " << numero;
            }

            cout << "\n";

            if (!fautes.empty())
            {
                detectes++;
            }
        }
    }

    // Afficher les statistiques finales.
    cout << "DETECTES " << detectes << "\n";
    cout << "NON_DETECTES " << nonDetectes << "\n";

    cout << "ANGLE_MORT";

    if (angleMort.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nomVariante : angleMort)
        {
            cout << " " << nomVariante;
        }
    }

    cout << "\n";

    return 0;
}