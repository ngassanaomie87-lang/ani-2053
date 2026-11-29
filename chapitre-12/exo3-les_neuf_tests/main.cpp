#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

struct SauvegardeAuto {
    long long intervalle;
    long long tempsEcoule = 0;
    bool change = false;
    const unordered_set<string>& fautes;

    void touch() {
        change = true;
        if (fautes.count("DEPUIS_MODIF") != 0) {
            tempsEcoule = 0;
        }
    }

    void saved() {
        if (fautes.count("SAVED_GARDE_SALETE") == 0) {
            change = false;
        }
        if (fautes.count("SAVED_GARDE_TEMPS") == 0) {
            tempsEcoule = 0;
        }
    }

    bool tick(long long duree) {
        if (fautes.count("ZERO_IGNORE") != 0 && duree <= 0) {
            return false;
        }

        if (duree > 0 ||
            (duree < 0 && fautes.count("NEGATIF_COMPTE") != 0)) {
            tempsEcoule += duree;
        }

        const bool verifieChangement =
            fautes.count("SANS_SALETE") == 0 || change;
        const bool intervalleAtteint =
            fautes.count("STRICT") != 0
                ? tempsEcoule > intervalle
                : tempsEcoule >= intervalle;
        return verifieChangement && intervalleAtteint;
    }
};

static bool aucunTickVrai(SauvegardeAuto& composant, int nombre,
                          long long duree) {
    bool aReponduVrai = false;
    for (int i = 0; i < nombre; ++i) {
        if (composant.tick(duree)) {
            aReponduVrai = true;
        }
    }
    return !aReponduVrai;
}

static string secours(const string& document,
                      const unordered_set<string>& fautes) {
    if (fautes.count("SECOURS_FIXE") != 0) {
        return "secours.nkref.auto";
    }
    if (fautes.count("SECOURS_EST_DOC") != 0) {
        return document;
    }
    if (document.empty() && fautes.count("SANS_NOM_VIDE") != 0) {
        return "";
    }
    return document.empty()
        ? "planche-sans-nom.nkref.auto"
        : document + ".auto";
}

static vector<bool> executerTests(const unordered_set<string>& fautes) {
    vector<bool> reussis(9, true);

    SauvegardeAuto test1{60, 0, false, fautes};
    reussis[0] = aucunTickVrai(test1, 3600, 1);

    SauvegardeAuto tests2et3{60, 0, false, fautes};
    tests2et3.touch();
    reussis[1] = aucunTickVrai(tests2et3, 59, 1);
    reussis[2] = tests2et3.tick(1);

    SauvegardeAuto tests4et5{60, 0, false, fautes};
    tests4et5.touch();
    for (int i = 0; i < 60; ++i) {
        tests4et5.tick(1);
    }
    tests4et5.saved();
    reussis[3] = aucunTickVrai(tests4et5, 120, 1);
    tests4et5.touch();
    reussis[4] = tests4et5.tick(0);

    SauvegardeAuto test6{10, 0, false, fautes};
    test6.touch();
    test6.saved();
    reussis[5] = aucunTickVrai(test6, 100, 1);

    const string chemin = "D:/planches/personnages.nkref";
    const string secoursChemin = secours(chemin, fautes);
    reussis[6] = secoursChemin != chemin;
    reussis[7] = secoursChemin.compare(0, chemin.size(), chemin) == 0;
    reussis[8] = !secours("", fautes).empty();

    return reussis;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string ligne;
    vector<string> sorties;
    vector<string> angleMort;
    size_t detectes = 0;
    size_t nonDetectes = 0;

    while (getline(cin, ligne)) {
        istringstream entree(ligne);
        string nom;
        if (!(entree >> nom)) {
            continue;
        }

        unordered_set<string> fautes;
        string faute;
        while (entree >> faute) {
            if (faute != "AUCUN") {
                fautes.insert(faute);
            }
        }

        const vector<bool> reussis = executerTests(fautes);
        bool tousReussis = true;
        ostringstream sortie;
        sortie << nom;
        if (fautes.empty()) {
            sortie << " PASSE";
        } else {
            for (size_t i = 0; i < reussis.size(); ++i) {
                if (!reussis[i]) {
                    tousReussis = false;
                }
            }

            if (tousReussis) {
                sortie << " PASSE";
                ++nonDetectes;
                angleMort.push_back(nom);
            } else {
                sortie << " ECHOUE";
                ++detectes;
                for (size_t i = 0; i < reussis.size(); ++i) {
                    if (!reussis[i]) {
                        sortie << ' ' << i + 1;
                    }
                }
            }
        }
        sorties.push_back(sortie.str());
    }

    for (const string& sortie : sorties) {
        cout << sortie << '\n';
    }
    cout << "DETECTES " << detectes << '\n';
    cout << "NON_DETECTES " << nonDetectes << '\n';
    cout << "ANGLE_MORT";
    if (angleMort.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : angleMort) {
            cout << ' ' << nom;
        }
    }
    cout << '\n';
    return 0;
}