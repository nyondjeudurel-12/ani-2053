#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <cctype>

using namespace std;

// Un sommet conserve ses coordonnées exactement comme elles sont écrites.
struct Sommet
{
    string x;
    string y;
    string z;
};

// Un triangle contient les indices de trois sommets.
struct Triangle
{
    int a;
    int b;
    int c;
};

// Un objet regroupe son nom et les triangles de ses faces.
struct Objet
{
    string nom;
    vector<Triangle> triangles;
    bool aUneFace = false;
};

// Une perte conserve son mot et son nombre d'apparitions.
struct Perte
{
    string mot;
    int nombre = 0;
};

// Extrait le nom du fichier sans son extension.
string NomSansExtension(const string& fichier)
{
    size_t position = fichier.find_last_of('.');

    if (position == string::npos)
    {
        return fichier;
    }

    return fichier.substr(0, position);
}

// Vérifie qu'un texte représente un entier.
bool LireEntier(const string& texte, int& valeur)
{
    if (texte.empty())
    {
        return false;
    }

    size_t debut = 0;

    if (texte[0] == '-' || texte[0] == '+')
    {
        debut = 1;
    }

    if (debut == texte.size())
    {
        return false;
    }

    for (size_t i = debut; i < texte.size(); ++i)
    {
        if (!isdigit(static_cast<unsigned char>(texte[i])))
        {
            return false;
        }
    }

    try
    {
        size_t position = 0;
        valeur = stoi(texte, &position);
        return position == texte.size();
    }
    catch (...)
    {
        return false;
    }
}

// Récupère uniquement le numéro de sommet avant le premier slash.
bool LireIndice(const string& element, int& indice)
{
    size_t position = element.find('/');
    string numero = element.substr(0, position);

    return LireEntier(numero, indice);
}

// Ajoute une perte en conservant l'ordre de sa première apparition.
void AjouterPerte(vector<Perte>& pertes, const string& mot)
{
    for (Perte& perte : pertes)
    {
        if (perte.mot == mot)
        {
            ++perte.nombre;
            return;
        }
    }

    pertes.push_back({mot, 1});
}

int main()
{
    string fichier;

    if (!getline(cin, fichier))
    {
        return 0;
    }

    // Prépare l'objet par défaut portant le nom du fichier.
    vector<Objet> objets;
    objets.push_back({NomSansExtension(fichier), {}, false});

    vector<Sommet> sommets;
    vector<Perte> pertes;

    int objetCourant = 0;
    int objetsVides = 0;
    int totalTriangles = 0;
    int facesTriangulees = 0;
    int numeroLigne = 0;

    string ligne;

    while (getline(cin, ligne))
    {
        ++numeroLigne;

        istringstream flux(ligne);
        string mot;

        if (!(flux >> mot))
        {
            continue;
        }

        // Les commentaires ne sont pas des pertes.
        if (mot == "#")
        {
            continue;
        }

        // Enregistre les coordonnées du sommet sans les convertir.
        if (mot == "v")
        {
            Sommet sommet;

            if (flux >> sommet.x >> sommet.y >> sommet.z)
            {
                sommets.push_back(sommet);
            }
        }
        // Ouvre un nouvel objet.
        else if (mot == "o")
        {
            string nom;

            if (flux >> nom)
            {
                objets.push_back({nom, {}, false});
                objetCourant = static_cast<int>(objets.size()) - 1;
                ++objetsVides;
            }
        }
        // Lit et triangule une face.
        else if (mot == "f")
        {
            vector<int> indices;
            string element;

            while (flux >> element)
            {
                int indice = 0;

                if (!LireIndice(element, indice))
                {
                    indice = 0;
                }

                indices.push_back(indice);
            }

            // Une face de moins de trois sommets est refusée.
            if (indices.size() < 3)
            {
                cout << "REFUS ligne " << numeroLigne
                     << " objet " << objets[objetCourant].nom
                     << " FACE_TROP_COURTE\n";
                return 0;
            }

            // Vérifie les indices dans leur ordre d'apparition.
            for (int indice : indices)
            {
                if (indice < 1 ||
                    indice > static_cast<int>(sommets.size()))
                {
                    cout << "REFUS ligne " << numeroLigne
                         << " objet " << objets[objetCourant].nom
                         << " SOMMET_ABSENT " << indice << '\n';
                    return 0;
                }
            }

            // Une face de plus de trois sommets est triangulée.
            if (indices.size() > 3)
            {
                ++facesTriangulees;
            }

            // Crée les triangles en éventail autour du premier sommet.
            for (size_t i = 1; i + 1 < indices.size(); ++i)
            {
                objets[objetCourant].triangles.push_back(
                    {indices[0], indices[i], indices[i + 1]}
                );

                ++totalTriangles;
            }

            objets[objetCourant].aUneFace = true;

            // Un objet qui reçoit une face n'est plus vide.
            if (objetCourant != 0)
            {
                --objetsVides;
            }
        }
        // Toute autre instruction est une information perdue.
        else
        {
            AjouterPerte(pertes, mot);
        }
    }

    // Affiche les objets ayant au moins une face.
    for (const Objet& objet : objets)
    {
        if (!objet.aUneFace)
        {
            continue;
        }

        cout << "solid " << objet.nom << '\n';

        for (const Triangle& triangle : objet.triangles)
        {
            const Sommet& a = sommets[triangle.a - 1];
            const Sommet& b = sommets[triangle.b - 1];
            const Sommet& c = sommets[triangle.c - 1];

            cout << "facet "
                 << a.x << ' ' << a.y << ' ' << a.z << " | "
                 << b.x << ' ' << b.y << ' ' << b.z << " | "
                 << c.x << ' ' << c.y << ' ' << c.z << '\n';
        }

        cout << "endsolid " << objet.nom << '\n';
    }

    // Affiche les statistiques de triangulation.
    cout << "TRIANGLES " << totalTriangles << '\n';
    cout << "TRIANGULEES " << facesTriangulees << '\n';

    // Affiche les pertes dans leur ordre d'apparition.
    for (const Perte& perte : pertes)
    {
        cout << "PERD " << perte.mot << ' ' << perte.nombre << '\n';
    }

    // Les objets ouverts sans face constituent une perte supplémentaire.
    if (objetsVides > 0)
    {
        cout << "PERD objet_vide " << objetsVides << '\n';
    }

    if (pertes.empty() && objetsVides == 0)
    {
        cout << "PERD RIEN\n";
    }

    return 0;
}
