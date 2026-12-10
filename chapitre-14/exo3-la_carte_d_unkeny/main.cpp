#include <iostream>
#include <map>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<string, long long> dossiers;
    long long racine = 0;
    long long fichiers = 0;
    string chemin;

    while (getline(cin, chemin)) {
        if (chemin.empty()) {
            continue;
        }

        ++fichiers;
        const size_t separateur = chemin.find('/');
        if (separateur == string::npos) {
            ++racine;
        } else {
            ++dossiers[chemin.substr(0, separateur)];
        }
    }

    string plusGrosDossier;
    long long plusGrosNombre = 0;
    long long deuxiemeNombre = 0;

    for (const auto& dossier : dossiers) {
        cout << dossier.first << ' ' << dossier.second << '\n';

        if (dossier.second > plusGrosNombre) {
            deuxiemeNombre = plusGrosNombre;
            plusGrosNombre = dossier.second;
            plusGrosDossier = dossier.first;
        } else if (dossier.second > deuxiemeNombre) {
            deuxiemeNombre = dossier.second;
        }
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';

    const bool deborde = dossiers.size() >= 2
        && plusGrosNombre >= 6
        && plusGrosNombre / deuxiemeNombre >= 3;
    cout << "DEBORDE "
         << (deborde ? plusGrosDossier : "AUCUN")
         << '\n';

    return 0;
}
