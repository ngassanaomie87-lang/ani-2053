#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Ligne {
    string type;
    string a;
    string b;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> coucheParComposant;
    int couches[3] = {0, 0, 0};
    vector<Ligne> lignes;

    string type;
    while (cin >> type) {
        if (type == "COMPOSANT") {
            string nom;
            int couche;
            cin >> nom >> couche;
            coucheParComposant[nom] = couche;
            ++couches[couche - 1];
        } else if (type == "UTILISE" || type == "TESTE") {
            Ligne ligne;
            ligne.type = type;
            cin >> ligne.a >> ligne.b;
            lignes.push_back(ligne);
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;
    vector<string> aRevoir;
    unordered_set<string> dejaARevoir;

    for (const Ligne& ligne : lignes) {
        auto composantA = coucheParComposant.find(ligne.a);
        string verdict;

        if (composantA == coucheParComposant.end()) {
            verdict = "INCONNU";
            ++inconnus;
        } else if (ligne.type == "UTILISE") {
            auto composantB = coucheParComposant.find(ligne.b);
            if (composantB == coucheParComposant.end()) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (composantA->second < composantB->second) {
                verdict = "MONTEE";
                ++montees;
                if (dejaARevoir.insert(ligne.a).second) {
                    aRevoir.push_back(ligne.a);
                }
            } else {
                verdict = "OK";
            }
        } else if (composantA->second < 3) {
            verdict = "GARDE_FOU";
            ++gardeFou;
            if (dejaARevoir.insert(ligne.a).second) {
                aRevoir.push_back(ligne.a);
            }
        } else {
            verdict = "OK";
        }

        cout << ligne.type << ' ' << ligne.a << ' ' << ligne.b
             << ' ' << verdict << '\n';
    }

    cout << "COUCHE1 " << couches[0] << '\n';
    cout << "COUCHE2 " << couches[1] << '\n';
    cout << "COUCHE3 " << couches[2] << '\n';
    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';
    cout << "A_REVOIR";
    if (aRevoir.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : aRevoir) {
            cout << ' ' << nom;
        }
    }
    cout << '\n';

    return 0;
}
