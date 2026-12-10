#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> membres;
    unordered_set<string> membresVus;
    vector<string> ordreMethodes;
    unordered_set<string> methodesVues;
    unordered_set<string> methodesPubliques;
    set<string> appelants;
    set<string> applications;
    long long corpsEvites = 0;
    bool appeleParMoteur = false;

    string ligne;
    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string genre;
        entree >> genre;

        if (genre == "MEMBRE") {
            string nom;
            entree >> nom;
            if (membresVus.insert(nom).second) {
                membres.push_back(nom);
            }
        } else if (genre == "METHODE") {
            string nom;
            string acces;
            entree >> nom >> acces;

            if (methodesVues.insert(nom).second) {
                ordreMethodes.push_back(nom);
            }
            if (acces == "PUBLIQUE") {
                methodesPubliques.insert(nom);
            }
        } else if (genre == "CORPS") {
            string nom;
            long long lignesCorps;
            entree >> nom >> lignesCorps;
            corpsEvites += lignesCorps;
        } else if (genre == "APPEL") {
            string chemin;
            entree >> chemin;
            if (appelants.insert(chemin).second) {
                if (chemin.compare(0, 7, "Engine/") == 0
                    || chemin.compare(0, 7, "Kernel/") == 0) {
                    appeleParMoteur = true;
                } else {
                    const size_t debutApplication = 13;
                    const size_t separateur = chemin.find('/', debutApplication);
                    applications.insert(chemin.substr(
                        debutApplication, separateur - debutApplication));
                }
            }
        }
    }

    cout << "POSSEDE " << membres.size();
    for (const string& membre : membres) {
        cout << ' ' << membre;
    }
    cout << '\n';

    cout << "APPELE_PAR ";
    if (appelants.empty()) {
        cout << "PERSONNE";
    } else if (appeleParMoteur) {
        cout << "MOTEUR";
    } else if (applications.size() == 1) {
        cout << "UNE_APPLICATION " << *applications.begin();
    } else {
        cout << "APPLICATIONS " << applications.size();
    }
    cout << '\n';

    cout << "APPELANTS " << appelants.size() << '\n';

    cout << "PROMET " << methodesPubliques.size();
    for (const string& methode : ordreMethodes) {
        if (methodesPubliques.count(methode) != 0) {
            cout << ' ' << methode;
        }
    }
    cout << '\n';

    cout << "CORPS_EVITES " << corpsEvites << '\n';
    cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << '\n';

    return 0;
}
