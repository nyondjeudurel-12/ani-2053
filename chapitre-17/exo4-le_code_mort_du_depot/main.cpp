#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

// Informations relatives à un membre déclaré.
struct Membre
{
    string nom;
    int ecritures = 0;
    int lectures = 0;
    bool douteux = false;
    bool trie = false;
    string verdict;
};

// Recherche un membre déclaré par son nom.
int trouverMembre(const vector<Membre>& membres, const string& nom)
{
    for (int i = 0; i < static_cast<int>(membres.size()); ++i)
    {
        if (membres[i].nom == nom)
            return i;
    }

    return -1;
}

// Vérifie si un nom commence par un préfixe donné.
bool commencePar(const string& nom, const string& prefixe)
{
    return nom.size() >= prefixe.size() &&
           nom.compare(0, prefixe.size(), prefixe) == 0;
}

int main()
{
    vector<Membre> membres;
    vector<string> prefixes;

    // Stocke les tris même si la déclaration arrive plus tard.
    unordered_map<string, string> tris;

    string ligne;

    // Lecture de toutes les instructions.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        string commande;
        string nom;

        size_t position = ligne.find(' ');
        if (position == string::npos)
            continue;

        commande = ligne.substr(0, position);

        if (commande == "MEMBRE")
        {
            nom = ligne.substr(position + 1);

            Membre membre;
            membre.nom = nom;

            membres.push_back(membre);
        }
        else if (commande == "MACRO")
        {
            string prefixe = ligne.substr(position + 1);
            prefixes.push_back(prefixe);
        }
        else if (commande == "ECRIT" || commande == "LIT")
        {
            size_t debutNom = position + 1;
            size_t finNom = ligne.find(' ', debutNom);

            if (finNom == string::npos)
                continue;

            nom = ligne.substr(debutNom, finNom - debutNom);

            int index = trouverMembre(membres, nom);

            if (index == -1)
                continue;

            if (commande == "ECRIT")
                membres[index].ecritures++;
            else
                membres[index].lectures++;
        }
        else if (commande == "TRI")
        {
            size_t debutNom = position + 1;
            size_t finNom = ligne.find(' ', debutNom);

            if (finNom == string::npos)
                continue;

            nom = ligne.substr(debutNom, finNom - debutNom);

            string verdict = ligne.substr(finNom + 1);

            tris[nom] = verdict;
        }
    }

    int lus = 0;
    int morts = 0;
    int douteux = 0;
    int tries = 0;
    int fauxPositifs = 0;
    int defauts = 0;
    int vraisPositifs = 0;

    // Classement des membres dans l'ordre de déclaration.
    for (Membre& membre : membres)
    {
        if (membre.lectures > 0)
        {
            lus++;
            continue;
        }

        // Vérifie si une macro peut fabriquer le nom.
        for (const string& prefixe : prefixes)
        {
            if (commencePar(membre.nom, prefixe))
            {
                membre.douteux = true;
                break;
            }
        }

        if (membre.douteux)
        {
            douteux++;
            continue;
        }

        morts++;

        auto recherche = tris.find(membre.nom);

        if (recherche != tris.end())
        {
            membre.trie = true;
            membre.verdict = recherche->second;

            tries++;

            if (membre.verdict == "FAUX_POSITIF")
            {
                fauxPositifs++;
            }
            else if (membre.verdict == "DEFAUT")
            {
                defauts++;
                vraisPositifs++;
            }
            else if (membre.verdict == "RESTE")
            {
                vraisPositifs++;
            }
        }
    }

    // Affichage des membres non lus.
    for (const Membre& membre : membres)
    {
        if (membre.lectures > 0)
            continue;

        if (membre.douteux)
        {
            cout << membre.nom << " DOUTEUX "
                 << membre.ecritures << '\n';
        }
        else
        {
            cout << membre.nom << " MORT "
                 << membre.ecritures;

            if (membre.trie)
                cout << " " << membre.verdict;

            cout << '\n';
        }
    }

    // Affichage des statistiques.
    cout << "LUS " << lus << '\n';
    cout << "MORTS " << morts << '\n';
    cout << "DOUTEUX " << douteux << '\n';
    cout << "TRIES " << tries << '\n';
    cout << "FAUX_POSITIFS " << fauxPositifs << '\n';
    cout << "DEFAUTS " << defauts << '\n';

    // Calcul de la précision.
    if (tries == 0)
    {
        cout << "PRECISION NON_MESUREE\n";
    }
    else
    {
        cout << "PRECISION "
             << vraisPositifs << "/"
             << tries << '\n';
    }

    return 0;
}
