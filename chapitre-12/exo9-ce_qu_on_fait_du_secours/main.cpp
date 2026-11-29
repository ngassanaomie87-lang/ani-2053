#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Demarrage {
    string nom;
    string document;
    string secours;
    string verrou;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Demarrage> demarrages;
    Demarrage demarrage;
    string etiquette;
    while (cin >> demarrage.nom >> etiquette >> demarrage.document >>
           etiquette >> demarrage.secours >> etiquette >> demarrage.verrou) {
        demarrages.push_back(demarrage);
    }

    long long proposes = 0;
    long long effaces = 0;
    long long lectureSeule = 0;

    for (const Demarrage& entree : demarrages) {
        const bool documentExiste = entree.document != "-";
        const bool secoursExiste = entree.secours != "-";
        string action;

        if (entree.verrou == "PRIS") {
            action = "LECTURE_SEULE";
            ++lectureSeule;
        } else if (!secoursExiste) {
            action = documentExiste ? "OUVRIR_DOCUMENT" : "PLANCHE_VIDE";
        } else if (!documentExiste) {
            action = "PROPOSER SANS_NOM";
            ++proposes;
        } else {
            const long long dateDocument = stoll(entree.document);
            const long long dateSecours = stoll(entree.secours);
            if (dateSecours <= dateDocument) {
                action = "EFFACER_SECOURS";
                ++effaces;
            } else {
                const long long avance = dateSecours - dateDocument;
                const long long minutes = avance / 60;
                const long long secondes = avance % 60;
                action = "PROPOSER " + to_string(minutes) + ":";
                if (secondes < 10) {
                    action += "0";
                }
                action += to_string(secondes);
                ++proposes;
            }
        }

        cout << entree.nom << ' ' << action << '\n';
    }

    cout << "PROPOSES " << proposes << '\n';
    cout << "EFFACES " << effaces << '\n';
    cout << "LECTURE_SEULE " << lectureSeule << '\n';
    return 0;
}
