#include <iostream>
#include <string>
#include <set>

using namespace std;

// Arrondit une division à l'entier le plus proche.
// Une moitié exacte est arrondie vers le haut.
long long arrondir(long long numerateur, long long denominateur)
{
    long long quotient = numerateur / denominateur;
    long long reste = numerateur % denominateur;

    if (reste >= (denominateur + 1) / 2)
    {
        quotient++;
    }

    return quotient;
}

int main()
{
    int n;
    cin >> n;

    long long fichiers = 0;
    long long regles = 0;
    long long glue = 0;

    // Conserve les dossiers différents sans doublons.
    set<string> dossiers;

    for (int i = 0; i < n; i++)
    {
        string chemin;
        string genre;
        long long lignes;

        cin >> chemin >> lignes >> genre;

        // Les fichiers PROJET ne sont pas comptabilisés.
        if (genre == "PROJET")
        {
            continue;
        }

        fichiers++;

        // Additionne les lignes selon le genre.
        if (genre == "REGLES")
        {
            regles += lignes;
        }
        else if (genre == "GLUE")
        {
            glue += lignes;
        }

        // Recherche le dernier séparateur du chemin.
        size_t position = chemin.find_last_of('/');

        string dossier;

        if (position == string::npos)
        {
            dossier = ".";
        }
        else
        {
            dossier = chemin.substr(0, position);
        }

        dossiers.insert(dossier);
    }

    // Calcule le nombre total de lignes.
    long long total = regles + glue;

    // Détermine le rapport règles / glue.
    string rapport;

    if (regles == 0 && glue == 0)
    {
        rapport = "AUCUN";
    }
    else if (regles == 0)
    {
        rapport = "SANS_REGLES";
    }
    else if (glue == 0)
    {
        rapport = "SANS_GLUE";
    }
    else if (glue >= regles)
    {
        rapport = "1:" + to_string(arrondir(glue, regles));
    }
    else
    {
        rapport = to_string(arrondir(regles, glue)) + ":1";
    }

    // Détermine la manière de lire le programme.
    string lecture;

    if (fichiers == 0)
    {
        lecture = "AUCUNE";
    }
    else if (dossiers.size() >= 2)
    {
        lecture = "PAR_DOSSIERS";
    }
    else
    {
        lecture = "BOUT_EN_BOUT";
    }

    // Affiche exactement les sept lignes demandées.
    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << total << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';
    cout << "RAPPORT " << rapport << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "LECTURE " << lecture << '\n';

    return 0;
}