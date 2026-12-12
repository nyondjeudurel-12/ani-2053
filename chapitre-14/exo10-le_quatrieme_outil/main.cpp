#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    // Durées cumulées de chaque action.
    long long mesure = 0;
    long long carte = 0;
    long long liste = 0;
    long long proposition = 0;
    long long source = 0;

    // Durée des sources commencées avant la première carte.
    long long sourceAvantCarte = 0;

    // Suivre les actions déjà rencontrées.
    bool vuMesure = false;
    bool vuCarte = false;
    bool vuListe = false;
    bool vuProposition = false;

    // Conserver l'ordre des premières apparitions.
    vector<string> ordre;

    // Informations sur l'action précédente.
    string actionPrecedente;
    long long minutePrecedente = 0;

    // Informations générales sur la séance.
    long long premiereMinute = 0;
    long long derniereMinute = 0;
    bool premiereLigne = true;

    long long minute;
    string action;

    // Lire les lignes jusqu'à FIN.
    while (cin >> minute >> action) {
        if (premiereLigne) {
            premiereMinute = minute;
            premiereLigne = false;
        }

        // La ligne actuelle termine la durée de l'action précédente.
        if (!actionPrecedente.empty()) {
            long long duree = minute - minutePrecedente;

            if (actionPrecedente == "MESURE") {
                mesure += duree;
            }
            else if (actionPrecedente == "CARTE") {
                carte += duree;
            }
            else if (actionPrecedente == "LISTE") {
                liste += duree;
            }
            else if (actionPrecedente == "PROPOSITION") {
                proposition += duree;
            }
            else if (actionPrecedente == "SOURCE") {
                source += duree;

                // Si aucune carte n'a encore commencé,
                // cette source a commencé avant la première carte.
                if (!vuCarte) {
                    sourceAvantCarte += duree;
                }
            }
        }

        derniereMinute = minute;

        // FIN termine la séance : aucune durée supplémentaire à calculer.
        if (action == "FIN") {
            break;
        }

        // Enregistrer la première apparition de chaque étape.
        if (action == "MESURE" && !vuMesure) {
            vuMesure = true;
            ordre.push_back("MESURE");
        }
        else if (action == "CARTE" && !vuCarte) {
            vuCarte = true;
            ordre.push_back("CARTE");
        }
        else if (action == "LISTE" && !vuListe) {
            vuListe = true;
            ordre.push_back("LISTE");
        }
        else if (action == "PROPOSITION" && !vuProposition) {
            vuProposition = true;
            ordre.push_back("PROPOSITION");
        }

        // Mémoriser l'action actuelle pour calculer sa durée
        // à la prochaine ligne.
        actionPrecedente = action;
        minutePrecedente = minute;
    }

    // Compter les quatre étapes présentes.
    int livrables = 0;

    if (vuMesure) livrables++;
    if (vuCarte) livrables++;
    if (vuListe) livrables++;
    if (vuProposition) livrables++;

    // Vérifier l'ordre des premières apparitions.
    bool ordreCorrect = true;

    if (ordre.size() == 4) {
        if (ordre[0] != "MESURE" ||
            ordre[1] != "CARTE" ||
            ordre[2] != "LISTE" ||
            ordre[3] != "PROPOSITION") {
            ordreCorrect = false;
        }
    }
    else {
        ordreCorrect = false;
    }

    // Calculer le temps total de la séance.
    long long temps = derniereMinute - premiereMinute;

    // Déterminer le verdict en respectant les priorités.
    string verdict;

    if (livrables < 4) {
        verdict = "INCOMPLET";
    }
    else if (!ordreCorrect) {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0) {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120) {
        verdict = "HORS_TEMPS";
    }
    else {
        verdict = "METHODE_TENUE";
    }

    // Afficher les neuf lignes demandées.
    cout << "MESURE " << mesure << '\n';
    cout << "CARTE " << carte << '\n';
    cout << "LISTE " << liste << '\n';
    cout << "PROPOSITION " << proposition << '\n';
    cout << "SOURCE " << source << '\n';
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    cout << "LIVRABLES " << livrables << '\n';
    cout << "TEMPS " << temps << '\n';
    cout << "VERDICT " << verdict << '\n';

    return 0;
}