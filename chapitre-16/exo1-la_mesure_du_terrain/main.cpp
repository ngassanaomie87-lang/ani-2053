#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> noms(n);
    vector<string> lieux;
    vector<int> lieuParFichier(n);
    vector<long long> lignes(n);
    vector<vector<int>> inclusions(n);
    unordered_map<string, int> indiceParNom;
    unordered_map<string, int> indiceParLieu;
    vector<int> nombreInclue(n, 0);

    long long total = 0;
    for (int i = 0; i < n; ++i) {
        string lieu;
        cin >> noms[i] >> lieu >> lignes[i];
        indiceParNom[noms[i]] = i;
        total += lignes[i];

        auto insertion = indiceParLieu.emplace(lieu, static_cast<int>(lieux.size()));
        if (insertion.second) {
            lieux.push_back(lieu);
        }
        lieuParFichier[i] = insertion.first->second;
    }

    int m;
    cin >> m;
    for (int i = 0; i < m; ++i) {
        string a;
        string b;
        cin >> a >> b;
        const int source = indiceParNom[a];
        const int cible = indiceParNom[b];
        inclusions[source].push_back(cible);
        ++nombreInclue[cible];
    }

    vector<int> entrees;
    for (int i = 0; i < n; ++i) {
        if (nombreInclue[i] == 0) {
            entrees.push_back(i);
        }
    }

    vector<long long> totalParLieu(lieux.size(), 0);
    for (int i = 0; i < n; ++i) {
        totalParLieu[lieuParFichier[i]] += lignes[i];
    }

    long long entreesLignes = 0;
    long long plusGrandAvec = -1;
    int commencerPar = -1;

    for (int entree : entrees) {
        entreesLignes += lignes[entree];

        vector<char> visite(n, false);
        vector<int> pile(1, entree);
        long long avec = 0;

        while (!pile.empty()) {
            const int courant = pile.back();
            pile.pop_back();
            if (visite[courant]) {
                continue;
            }

            visite[courant] = true;
            avec += lignes[courant];
            for (int inclus : inclusions[courant]) {
                if (!visite[inclus]) {
                    pile.push_back(inclus);
                }
            }
        }

        cout << noms[entree] << " SEUL " << lignes[entree]
             << " AVEC " << avec << '\n';

        if (avec > plusGrandAvec) {
            plusGrandAvec = avec;
            commencerPar = entree;
        }
    }

    for (size_t i = 0; i < lieux.size(); ++i) {
        cout << "LIEU " << lieux[i] << ' ' << totalParLieu[i] << '\n';
    }

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entreesLignes << '\n';
    cout << "CACHEES " << total - entreesLignes << '\n';
    cout << "COMMENCER_PAR ";
    if (commencerPar == -1) {
        cout << "AUCUN\n";
    } else {
        cout << noms[commencerPar] << '\n';
    }

    int part = 0;
    if (commencerPar != -1 && total != 0) {
        const long long valeur = plusGrandAvec;
        long long reste = 0;
        for (int i = 0; i < 100; ++i) {
            if (reste >= total - valeur) {
                reste -= total - valeur;
                ++part;
            } else {
                reste += valeur;
            }
        }
    }
    cout << "PART " << part << '\n';

    return 0;
}
