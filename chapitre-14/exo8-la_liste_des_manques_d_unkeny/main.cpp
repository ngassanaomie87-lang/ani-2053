#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Manque {
    string nom;
    int verdict;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Manque> groupes[4];
    int offerts = 0;
    int dettes = 0;
    int ecartes = 0;

    for (int i = 0; i < n; ++i) {
        string genre;
        cin >> genre;

        if (genre == "QUESTION") {
            string nom, reponse, valeur, cout;
            cin >> nom >> reponse >> valeur >> cout;
            if (reponse == "OUI") {
                ++offerts;
                continue;
            }

            int verdict;
            if (valeur == "FORTE") {
                verdict = cout == "FAIBLE" ? 0 : 1;
            } else {
                verdict = cout == "FAIBLE" ? 2 : 3;
            }
            groupes[verdict].push_back({nom, verdict});
        } else {
            string nom;
            cin >> nom;
            if (genre == "DETTE") {
                ++dettes;
            } else {
                ++ecartes;
            }
        }
    }

    const char* verdicts[] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"};
    int manques = 0;
    for (const auto& groupe : groupes) {
        manques += static_cast<int>(groupe.size());
    }

    for (int i = 0; i < 4; ++i) {
        for (const Manque& manque : groupes[i]) {
            cout << manque.nom << ' ' << verdicts[manque.verdict] << '\n';
        }
    }

    cout << "OFFERTS " << offerts << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DETTES " << dettes << '\n';
    cout << "ECARTES " << ecartes << '\n';
    if (manques == 0) {
        cout << "LISTE VIDE\n";
    } else {
        bool aJamais = !groupes[3].empty();
        cout << "LISTE " << (manques >= 3 && !aJamais ? "SANS_REFUS" : "DECIDEE") << '\n';
    }

    return 0;
}
