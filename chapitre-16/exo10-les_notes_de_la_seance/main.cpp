#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Correction {
    string nom;
    long long valeur;
    long long cout;
};

static void AfficherNoms(const vector<string>& noms) {
    if (noms.empty()) {
        cout << " AUCUN";
        return;
    }
    for (const string& nom : noms) {
        cout << ' ' << nom;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t notes = 0;
    size_t hesitations = 0;
    size_t questions = 0;
    size_t contournements = 0;
    size_t nonEssayes = 0;
    size_t abandons = 0;
    size_t annulations = 0;
    string premiereAnnulation = "AUCUNE";
    vector<string> plusGraves;
    vector<Correction> corrections;
    unordered_map<string, size_t> indiceCorrection;

    string heure;
    string genre;
    string nom;
    long long secondes;
    long long valeur;
    long long coutCorrection;

    while (cin >> heure >> genre >> secondes >> valeur >> coutCorrection >> nom) {
        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }

        ++notes;
        if (genre == "HESITATION") {
            ++hesitations;
        } else if (genre == "QUESTION") {
            ++questions;
        } else if (genre == "CONTOURNEMENT") {
            ++contournements;
        } else if (genre == "NON_ESSAYE") {
            ++nonEssayes;
        } else if (genre == "ABANDON") {
            ++abandons;
            plusGraves.push_back(nom);
        } else if (genre == "ANNULATION") {
            ++annulations;
            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = heure;
            }
        }

        const auto existante = indiceCorrection.find(nom);
        if (existante == indiceCorrection.end()) {
            indiceCorrection[nom] = corrections.size();
            corrections.push_back({nom, valeur, coutCorrection});
        } else {
            Correction& correction = corrections[existante->second];
            correction.valeur = max(correction.valeur, valeur);
        }
    }

    vector<string> jourMeme;
    vector<Correction> ensuite;
    for (const Correction& correction : corrections) {
        if (correction.cout <= 5) {
            jourMeme.push_back(correction.nom);
        } else {
            ensuite.push_back(correction);
        }
    }

    stable_sort(ensuite.begin(), ensuite.end(), [](const Correction& a, const Correction& b) {
        if (a.valeur != b.valeur) {
            return a.valeur > b.valeur;
        }
        if (a.cout != b.cout) {
            return a.cout < b.cout;
        }
        return false;
    });

    vector<string> ensuiteNoms;
    for (const Correction& correction : ensuite) {
        ensuiteNoms.push_back(correction.nom);
    }

    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandons << '\n';
    cout << "ANNULATIONS " << annulations << '\n';
    cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';
    cout << "LE_PLUS_GRAVE";
    AfficherNoms(plusGraves);
    cout << '\n';
    cout << "JOUR_MEME";
    AfficherNoms(jourMeme);
    cout << '\n';
    cout << "ENSUITE";
    AfficherNoms(ensuiteNoms);
    cout << '\n';

    return 0;
}
