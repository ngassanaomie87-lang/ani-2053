#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    uint64_t sommets = 0;
    uint64_t uvs = 0;
    uint64_t normales = 0;
    uint64_t faces = 0;
    uint64_t triangles = 0;
    bool uvsUtilisees = false;
    vector<string> objets;
    string ligne;

    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string type;
        entree >> type;

        if (type == "v") {
            ++sommets;
        } else if (type == "vt") {
            ++uvs;
        } else if (type == "vn") {
            ++normales;
        } else if (type == "f") {
            ++faces;
            uint64_t coins = 0;
            string coin;
            while (entree >> coin) {
                ++coins;
                const size_t premiereBarre = coin.find('/');
                if (premiereBarre != string::npos) {
                    const size_t secondeBarre = coin.find('/', premiereBarre + 1);
                    const size_t debutUv = premiereBarre + 1;
                    if (debutUv < coin.size()
                        && (secondeBarre == string::npos || debutUv < secondeBarre)) {
                        uvsUtilisees = true;
                    }
                }
            }
            if (coins >= 3) {
                triangles += coins - 2;
            }
        } else if (type == "o") {
            string nom;
            if (entree >> nom) {
                objets.push_back(nom);
            }
        }
    }

    cout << "SOMMETS " << sommets << '\n';
    cout << "UV " << uvs << '\n';
    cout << "NORMALES " << normales << '\n';
    cout << "FACES " << faces << '\n';
    cout << "TRIANGLES " << triangles << '\n';
    cout << "UV_UTILISEES " << (uvsUtilisees ? "OUI" : "NON") << '\n';
    cout << "OBJETS " << objets.size();
    for (const string& objet : objets) {
        cout << ' ' << objet;
    }
    cout << '\n';
    return 0;
}
