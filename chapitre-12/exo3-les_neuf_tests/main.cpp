#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// Représente le composant de sauvegarde automatique.
struct Autosave
{
    int intervalle = 60;
    int temps = 0;
    bool change = false;

    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;

    // Signaler qu'une modification a eu lieu.
    void Touch()
    {
        change = true;

        if (depuisModif)
        {
            temps = 0;
        }
    }

    // Avancer le temps et décider si une sauvegarde est nécessaire.
    bool Tick(int d)
    {
        if (zeroIgnore && d <= 0)
        {
            return false;
        }

        if (d > 0 || (negatifCompte && d < 0))
        {
            temps += d;
        }

        bool intervalleAtteint;

        if (strict)
        {
            intervalleAtteint = temps > intervalle;
        }
        else
        {
            intervalleAtteint = temps >= intervalle;
        }

        if (sansSalete)
        {
            return intervalleAtteint;
        }

        return change && intervalleAtteint;
    }

    // Signaler qu'une sauvegarde a réussi.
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

// Activer les fautes d'une variante.
void activerFautes(Autosave& a, const vector<string>& fautes)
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
    }
}

// Exécuter les neuf tests et retourner les numéros échoués.
vector<int> executerTests(const vector<string>& fautes)
{
    Autosave a;
    activerFautes(a, fautes);

    vector<int> echecs;

    // Test 1 : sans modification, aucune sauvegarde.
    {
        Autosave test = a;

        bool resultat = false;

        for (int i = 0; i < 3600; i++)
        {
            if (test.Tick(1))
                resultat = true;
        }

        if (resultat)
            echecs.push_back(1);
    }

    // Test 2 et 3 : même composant, sans réinitialisation.
    {
        Autosave test = a;
        test.Touch();

        bool resultat2 = false;

        for (int i = 0; i < 59; i++)
        {
            if (test.Tick(1))
                resultat2 = true;
        }

        if (resultat2)
            echecs.push_back(2);

        // Test 3 : le Tick suivant doit déclencher la sauvegarde.
        bool resultat3 = test.Tick(1);

        if (!resultat3)
            echecs.push_back(3);
    }

    // Test 4 et 5 : même composant après Saved().
    {
        Autosave test = a;
        test.Touch();

        bool resultat4 = false;

        for (int i = 0; i < 60; i++)
        {
            if (test.Tick(1))
                resultat4 = true;
        }

        if (!resultat4)
        {
            echecs.push_back(4);
        }
        else
        {
            // On simule une sauvegarde réussie.
            test.Saved();

            // Test 4 : après Saved(), 120 ticks ne doivent rien déclencher.
            bool resultatApresSaved = false;

            for (int i = 0; i < 120; i++)
            {
                if (test.Tick(1))
                    resultatApresSaved = true;
            }

            if (resultatApresSaved)
                echecs.push_back(4);
        }

        // Test 5 : nouvelle modification puis Tick(0).
        test.Touch();

        bool resultat5 = test.Tick(0);

        if (!resultat5)
            echecs.push_back(5);
    }

    // Test 6 : vérifier que Saved() efface bien le drapeau.
    {
        Autosave test = a;
        test.intervalle = 10;

        test.Touch();
        test.Saved();

        bool resultat = false;

        for (int i = 0; i < 100; i++)
        {
            if (test.Tick(1))
                resultat = true;
        }

        if (resultat)
            echecs.push_back(6);
    }

    // Test 7 et 8 : vérifier le nom du secours.
    {
        const string document = "D:/planches/personnages.nkref";

        string nom = Secours(
            document,
            false,
            false,
            false
        );

        // Test 7 : le secours ne doit pas être le document original.
        if (nom == document)
            echecs.push_back(7);

        // Test 8 : le secours doit commencer par le chemin du document.
        if (nom.find(document) != 0)
            echecs.push_back(8);
    }

    // Test 9 : vérifier le secours sans nom de document.
    {
        string nom = Secours(
            "",
            false,
            false,
            false
        );

        if (nom.empty())
            echecs.push_back(9);
    }

    return echecs;
}

int main()
{
    string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    vector<string> angleMort;

    // Lire chaque variante ligne par ligne.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        istringstream flux(ligne);

        string nom;
        flux >> nom;

        vector<string> fautes;
        string faute;

        // Lire toutes les fautes de cette variante.
        while (flux >> faute)
        {
            if (faute != "AUCUN")
            {
                fautes.push_back(faute);
            }
        }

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