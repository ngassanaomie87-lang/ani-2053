#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t profondeur;
    long long valeur;
    cin >> profondeur >> valeur;

    vector<long long> passe;
    vector<long long> futur;
    long long dernierGeste = 0;
    uint64_t empiles = 0;
    uint64_t fusionnes = 0;
    uint64_t oublies = 0;

    string ordre;
    while (cin >> ordre) {
        if (ordre == "AVANT") {
            long long geste;
            cin >> geste;

            if (geste != 0 && geste == dernierGeste && !passe.empty()) {
                ++fusionnes;
                continue;
            }

            dernierGeste = geste;
            passe.push_back(valeur);
            ++empiles;
            futur.clear();
            while (passe.size() > profondeur) {
                passe.erase(passe.begin());
                ++oublies;
            }
        } else if (ordre == "POSER") {
            cin >> valeur;
        } else if (ordre == "FIN") {
            dernierGeste = 0;
        } else if (ordre == "ANNULER") {
            if (passe.empty()) {
                cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(valeur);
                valeur = passe.back();
                passe.pop_back();
                dernierGeste = 0;
                cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            if (futur.empty()) {
                cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();
                dernierGeste = 0;
                cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    cout << "VALEUR " << valeur << '\n';
    cout << "PASSES " << passe.size() << '\n';
    cout << "FUTURS " << futur.size() << '\n';
    cout << "EMPILES " << empiles << '\n';
    cout << "FUSIONNES " << fusionnes << '\n';
    cout << "OUBLIES " << oublies << '\n';
    return 0;
}
