#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    uint64_t binaires = 0;
    uint64_t textes = 0;
    uint64_t sommets = 0;
    string ligne;

    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string type;
        entree >> type;

        if (type == "FICHIER") {
            string nom;
            uint64_t taille;
            uint64_t triangles;
            entree >> nom >> taille >> triangles;

            if (taille >= 84 && taille == 84 + 50 * triangles) {
                const uint64_t nombreSommets = 3 * triangles;
                cout << nom << " BINAIRE " << triangles
                     << " TRIANGLES " << nombreSommets << " SOMMETS\n";
                ++binaires;
                sommets += nombreSommets;
            } else {
                cout << nom << " TEXTE\n";
                ++textes;
            }
        } else if (type == "EXPORT") {
            string nom;
            uint64_t triangles;
            entree >> nom >> triangles;
            cout << nom << " TAILLE " << 84 + 50 * triangles << '\n';
        } else if (type == "SOURCE") {
            vector<string> gardees;
            vector<string> perdues;
            string propriete;

            while (entree >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    gardees.push_back(propriete);
                } else {
                    perdues.push_back(propriete);
                }
            }

            cout << "GARDE";
            if (gardees.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& element : gardees) {
                    cout << ' ' << element;
                }
            }
            cout << '\n';

            cout << "PERDU";
            if (perdues.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& element : perdues) {
                    cout << ' ' << element;
                }
            }
            cout << '\n';
        }
    }

    cout << "BINAIRES " << binaires << '\n';
    cout << "TEXTES " << textes << '\n';
    cout << "SOMMETS " << sommets << '\n';
    return 0;
}
