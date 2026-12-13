#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Evenement {
    long long minute;
    string action;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const string actions[] = {"MESURE", "CARTE", "LISTE", "PROPOSITION", "SOURCE"};
    vector<Evenement> evenements;
    string ligne;
    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        Evenement evenement;
        if (entree >> evenement.minute >> evenement.action) {
            evenements.push_back(evenement);
            if (evenement.action == "FIN") {
                break;
            }
        }
    }

    long long durees[5] = {};
    long long premieres[4] = {-1, -1, -1, -1};
    long long sourceAvantCarte = 0;
    long long debut = evenements.empty() ? 0 : evenements.front().minute;
    long long fin = debut;
    int livrables = 0;
    bool carteVue = false;

    for (size_t evenementIndex = 0; evenementIndex < evenements.size(); ++evenementIndex) {
        const Evenement& evenement = evenements[evenementIndex];
        if (evenement.action == "FIN") {
            fin = evenement.minute;
            break;
        }

        if (evenementIndex + 1 >= evenements.size()) {
            break;
        }
        const long long duree = evenements[evenementIndex + 1].minute - evenement.minute;
        for (int i = 0; i < 5; ++i) {
            if (evenement.action == actions[i]) {
                durees[i] += duree;
                if (i == 4 && !carteVue) {
                    sourceAvantCarte += duree;
                }
                break;
            }
        }

        if (evenement.action == "CARTE") {
            carteVue = true;
        }
        for (int i = 0; i < 4; ++i) {
            if (evenement.action == actions[i] && premieres[i] < 0) {
                premieres[i] = evenement.minute;
                ++livrables;
                break;
            }
        }
    }

    const long long temps = fin - debut;
    string verdict;
    if (livrables < 4) {
        verdict = "INCOMPLET";
    } else if (!(premieres[0] < premieres[1] && premieres[1] < premieres[2]
                 && premieres[2] < premieres[3])) {
        verdict = "DESORDRE";
    } else if (sourceAvantCarte > 0) {
        verdict = "SOURCE_TROP_TOT";
    } else if (temps > 120) {
        verdict = "HORS_TEMPS";
    } else {
        verdict = "METHODE_TENUE";
    }

    for (int i = 0; i < 5; ++i) {
        cout << actions[i] << ' ' << durees[i] << '\n';
    }
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    cout << "LIVRABLES " << livrables << '\n';
    cout << "TEMPS " << temps << '\n';
    cout << "VERDICT " << verdict << '\n';

    return 0;
}