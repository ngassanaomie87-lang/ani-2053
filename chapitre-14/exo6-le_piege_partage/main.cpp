#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Piege {
    string etiquette;
    unordered_set<string> applications;
    long long commentaires = 0;
};

struct Correction {
    string endroit;
    long long appelants;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Piege> pieges;
    unordered_map<string, size_t> indexPieges;

    for (int i = 0; i < n; ++i) {
        string application, lieu, etiquette;
        cin >> application >> lieu >> etiquette;

        auto insertion = indexPieges.emplace(etiquette, pieges.size());
        if (insertion.second) {
            pieges.push_back(Piege{etiquette, {}, 0});
        }
        Piege& piege = pieges[insertion.first->second];
        piege.applications.insert(application);
        ++piege.commentaires;
    }

    int m;
    cin >> m;

    unordered_map<string, vector<Correction>> corrections;
    for (int i = 0; i < m; ++i) {
        string etiquette, endroit;
        long long appelants;
        cin >> etiquette >> endroit >> appelants;
        corrections[etiquette].push_back({endroit, appelants});
    }

    long long bibliotheque = 0;
    long long locaux = 0;
    long long commentairesEvites = 0;
    long long casseTotal = 0;

    for (const Piege& piege : pieges) {
        const long long nombreApplications = static_cast<long long>(piege.applications.size());
        if (nombreApplications < 2) {
            cout << piege.etiquette << " LOCAL " << nombreApplications << '\n';
            ++locaux;
            continue;
        }

        cout << piege.etiquette << " BIBLIOTHEQUE " << nombreApplications;
        commentairesEvites += piege.commentaires;
        ++bibliotheque;

        const auto trouve = corrections.find(piege.etiquette);
        if (trouve == corrections.end() || trouve->second.empty()) {
            cout << " CORRIGER AUCUN\n";
            continue;
        }

        const Correction* meilleure = &trouve->second.front();
        for (const Correction& correction : trouve->second) {
            if (correction.appelants < meilleure->appelants) {
                meilleure = &correction;
            }
        }
        cout << " CORRIGER " << meilleure->endroit << " CASSE " << meilleure->appelants << '\n';
        casseTotal += meilleure->appelants;
    }

    cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
    cout << "LOCAUX " << locaux << '\n';
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}
