#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static bool TerminePar(const string& valeur, const string& suffixe) {
    return valeur.size() >= suffixe.size() &&
        valeur.compare(valeur.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}

static string Minuscule(string valeur) {
    transform(valeur.begin(), valeur.end(), valeur.begin(),
              [](unsigned char caractere) {
                  return static_cast<char>(tolower(caractere));
              });
    return valeur;
}

static bool EstDansSrc(const string& chemin) {
    size_t debut = 0;
    size_t separateur = chemin.find('/');
    while (separateur != string::npos) {
        if (chemin.substr(debut, separateur - debut) == "src") {
            return true;
        }
        debut = separateur + 1;
        separateur = chemin.find('/', debut);
    }
    return false;
}

static bool EstSource(const string& chemin) {
    return TerminePar(chemin, ".cpp") ||
        TerminePar(chemin, ".h") ||
        TerminePar(chemin, ".hpp") ||
        TerminePar(chemin, ".inl") ||
        EstDansSrc(chemin);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<string> chemins;
    unordered_map<string, long long> lignesParChemin;
    chemins.reserve(n);

    for (int i = 0; i < n; ++i) {
        string chemin;
        long long lignes;
        cin >> chemin >> lignes;
        chemins.push_back(chemin);
        lignesParChemin[chemin] = lignes;
    }

    int m;
    cin >> m;
    vector<string> besoins;
    besoins.reserve(m);
    for (int i = 0; i < m; ++i) {
        string besoin;
        cin >> besoin;
        besoins.push_back(besoin);
    }

    string programme;
    for (const string& chemin : chemins) {
        if (chemin.find('/') == string::npos && TerminePar(chemin, ".exe")) {
            programme = chemin;
            break;
        }
    }

    const bool programmeAbsent = programme.empty();
    const string programmeMinuscule = Minuscule(programme);
    const bool programmeDouteux = !programmeAbsent &&
        (programmeMinuscule == "a.exe" ||
         programmeMinuscule.find("debug") != string::npos);

    vector<string> besoinsAbsents;
    for (const string& besoin : besoins) {
        if (lignesParChemin.find(besoin) == lignesParChemin.end()) {
            besoinsAbsents.push_back(besoin);
        }
    }

    bool exemplePresent = false;
    vector<string> aRetirer;
    for (const string& chemin : chemins) {
        if (chemin.compare(0, 9, "exemples/") == 0 && chemin.size() > 9) {
            exemplePresent = true;
        }
        if (EstSource(chemin)) {
            aRetirer.push_back(chemin);
        }
    }

    const auto lisezmoi = lignesParChemin.find("LISEZMOI.txt");
    const bool modeAbsent = lisezmoi == lignesParChemin.end() || lisezmoi->second == 0;
    const bool modeTropLong = !modeAbsent && lisezmoi->second > 11;
    const bool manquesPresent = lignesParChemin.find("MANQUES.txt") != lignesParChemin.end() &&
        lignesParChemin["MANQUES.txt"] > 0;
    const bool contactPresent = lignesParChemin.find("CONTACT.txt") != lignesParChemin.end() &&
        lignesParChemin["CONTACT.txt"] > 0;

    const bool livrable = !programmeAbsent && !programmeDouteux &&
        besoinsAbsents.empty() && exemplePresent && !modeAbsent && !modeTropLong &&
        manquesPresent && contactPresent && aRetirer.empty();

    if (programmeAbsent) {
        cout << "PROGRAMME MANQUE\n";
    } else {
        cout << "PROGRAMME " << (programmeDouteux ? "DOUTEUX " : "OK ")
             << programme << '\n';
    }

    if (besoinsAbsents.empty()) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";
        for (const string& chemin : besoinsAbsents) {
            cout << ' ' << chemin;
        }
        cout << '\n';
    }

    cout << "EXEMPLE " << (exemplePresent ? "OK" : "MANQUE") << '\n';
    if (modeAbsent) {
        cout << "MODE_D_EMPLOI MANQUE\n";
    } else {
        cout << "MODE_D_EMPLOI " << (modeTropLong ? "TROP_LONG" : "OK") << '\n';
    }
    cout << "MANQUES " << (manquesPresent ? "OK" : "MANQUE") << '\n';
    cout << "CONTACT " << (contactPresent ? "OK" : "MANQUE") << '\n';
    cout << "SOURCES " << aRetirer.size() << '\n';
    cout << "A_RETIRER";
    if (aRetirer.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& chemin : aRetirer) {
            cout << ' ' << chemin;
        }
    }
    cout << '\n';
    cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << '\n';

    return 0;
}
