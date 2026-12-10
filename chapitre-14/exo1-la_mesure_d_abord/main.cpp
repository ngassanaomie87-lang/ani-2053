#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long fichiers = 0;
    long long regles = 0;
    long long glue = 0;
    unordered_set<string> dossiers;

    for (int i = 0; i < n; ++i) {
        string chemin;
        long long lignes;
        string genre;
        cin >> chemin >> lignes >> genre;

        if (genre == "PROJET") {
            continue;
        }

        ++fichiers;
        const size_t separateur = chemin.find_last_of('/');
        dossiers.insert(separateur == string::npos
            ? "."
            : chemin.substr(0, separateur));

        if (genre == "REGLES") {
            regles += lignes;
        } else if (genre == "GLUE") {
            glue += lignes;
        }
    }

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << regles + glue << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';

    cout << "RAPPORT ";
    if (regles == 0 && glue == 0) {
        cout << "AUCUN\n";
    } else if (regles == 0) {
        cout << "SANS_REGLES\n";
    } else if (glue == 0) {
        cout << "SANS_GLUE\n";
    } else if (glue >= regles) {
        const long long quotient = glue / regles;
        const long long reste = glue % regles;
        const long long arrondi = quotient
            + (reste >= regles / 2 + regles % 2 ? 1 : 0);
        cout << "1:" << arrondi << '\n';
    } else {
        const long long quotient = regles / glue;
        const long long reste = regles % glue;
        const long long arrondi = quotient
            + (reste >= glue / 2 + glue % 2 ? 1 : 0);
        cout << arrondi << ":1\n";
    }

    cout << "DOSSIERS " << dossiers.size() << '\n';
    if (fichiers == 0) {
        cout << "LECTURE AUCUNE\n";
    } else if (dossiers.size() >= 2) {
        cout << "LECTURE PAR_DOSSIERS\n";
    } else {
        cout << "LECTURE BOUT_EN_BOUT\n";
    }

    return 0;
}
