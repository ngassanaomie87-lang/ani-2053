#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Calcul {
    string nom;
    long long endroits = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_set<string> offres;
    vector<Calcul> calculs;
    unordered_map<string, size_t> indexCalculs;
    long long appels = 0;

    string ligne;
    while (getline(cin, ligne)) {
        string premier, action, nom;
        if (!(istringstream(ligne) >> premier)) {
            continue;
        }

        if (premier == "OFFRE") {
            if (istringstream(ligne) >> action >> nom) {
                offres.insert(nom);
            }
        } else if (istringstream(ligne) >> premier >> action >> nom) {
            if (action == "APPELLE") {
                ++appels;
            } else if (action == "CALCULE") {
                auto insertion = indexCalculs.emplace(nom, calculs.size());
                if (insertion.second) {
                    calculs.push_back({nom, 0});
                }
                ++calculs[insertion.first->second].endroits;
            }
        }
    }

    long long manques = 0;
    long long doublons = 0;
    string premierManque;
    long long maximumEndroits = -1;

    for (const Calcul& calcul : calculs) {
        const bool doublon = offres.count(calcul.nom) != 0;
        cout << calcul.nom << (doublon ? " DOUBLON " : " MANQUE ")
             << calcul.endroits << '\n';

        if (doublon) {
            ++doublons;
        } else {
            ++manques;
            if (calcul.endroits > maximumEndroits) {
                maximumEndroits = calcul.endroits;
                premierManque = calcul.nom;
            }
        }
    }

    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "PREMIER_MANQUE "
         << (premierManque.empty() ? "AUCUN" : premierManque) << '\n';

    return 0;
}
