#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Membre {
    string nom;
    bool declare = false;
    bool ecrit = false;
    bool lu = false;
    string premiereEcriture;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, Membre> membres;
    vector<string> ordreDeclarations;
    unordered_map<string, vector<string>> membresParGetter;
    unordered_set<string> gettersAppeles;
    long long ignores = 0;

    string ligne;
    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string lieu;
        string genre;
        if (!(entree >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ++ignores;
            continue;
        }

        string nom;
        if (genre == "DECL") {
            if (entree >> nom) {
                Membre& membre = membres[nom];
                if (!membre.declare) {
                    membre.nom = nom;
                    membre.declare = true;
                    ordreDeclarations.push_back(nom);
                }
            }
        } else if (genre == "ECRIT") {
            if (entree >> nom) {
                Membre& membre = membres[nom];
                membre.nom = nom;
                if (!membre.ecrit) {
                    membre.premiereEcriture = lieu;
                    membre.ecrit = true;
                }
            }
        } else if (genre == "LU") {
            if (entree >> nom) {
                Membre& membre = membres[nom];
                membre.nom = nom;
                membre.lu = true;
            }
        } else if (genre == "GETTER") {
            string getter;
            if (entree >> getter >> nom) {
                membresParGetter[getter].push_back(nom);
            }
        } else if (genre == "APPEL") {
            string getter;
            if (entree >> getter) {
                gettersAppeles.insert(getter);
            }
        }
    }

    for (const string& getter : gettersAppeles) {
        const auto trouve = membresParGetter.find(getter);
        if (trouve == membresParGetter.end()) {
            continue;
        }
        for (const string& nom : trouve->second) {
            membres[nom].lu = true;
        }
    }

    long long morts = 0;
    for (const string& nom : ordreDeclarations) {
        const Membre& membre = membres[nom];
        cout << nom << ' ';
        if (!membre.ecrit) {
            cout << "JAMAIS_ECRIT\n";
        } else if (membre.lu) {
            cout << "VIVANT\n";
        } else {
            cout << "MORT " << membre.premiereEcriture << '\n';
            ++morts;
        }
    }

    cout << "MORTS " << morts << '\n';
    cout << "IGNORES " << ignores << '\n';
    return 0;
}
