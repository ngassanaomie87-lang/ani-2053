#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Besoin> besoins;
    unordered_set<string> livres;
    vector<string> actions;

    string ligne;
    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string commande;
        if (!(entree >> commande)) {
            continue;
        }

        if (commande == "BESOIN") {
            Besoin besoin;
            entree >> besoin.nom >> besoin.moment;
            besoins.push_back(besoin);
        } else if (commande == "LIVRE") {
            string nom;
            entree >> nom;
            livres.insert(nom);
        } else if (commande == "SEANCE") {
            string action;
            while (entree >> action) {
                actions.push_back(action);
            }
        }
    }

    const unordered_set<string> initialementLivres = livres;
    vector<string> moments;
    moments.push_back("LANCEMENT");
    moments.insert(moments.end(), actions.begin(), actions.end());

    size_t essais = 0;
    size_t ajoutees = 0;
    while (true) {
        ++essais;
        bool manqueTrouve = false;

        for (const string& moment : moments) {
            for (const Besoin& besoin : besoins) {
                if (besoin.moment == moment && livres.find(besoin.nom) == livres.end()) {
                    cout << "ESSAI " << essais << ' ' << moment
                         << " MANQUE " << besoin.nom << '\n';
                    livres.insert(besoin.nom);
                    ++ajoutees;
                    manqueTrouve = true;
                    break;
                }
            }
            if (manqueTrouve) {
                break;
            }
        }

        if (!manqueTrouve) {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    unordered_set<string> actionsEssayees(actions.begin(), actions.end());
    unordered_set<string> risquesVus;
    vector<string> risques;
    for (const Besoin& besoin : besoins) {
        if (besoin.moment != "LANCEMENT" &&
            actionsEssayees.find(besoin.moment) == actionsEssayees.end() &&
            initialementLivres.find(besoin.nom) == initialementLivres.end() &&
            risquesVus.insert(besoin.nom).second) {
            risques.push_back(besoin.nom);
        }
    }

    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutees << '\n';
    cout << "RISQUES";
    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& risque : risques) {
            cout << ' ' << risque;
        }
    }
    cout << '\n';

    return 0;
}
