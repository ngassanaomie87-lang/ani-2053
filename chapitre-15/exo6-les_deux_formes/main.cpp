#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct CoutOperation {
    string nom;
    uint64_t inverse;
    uint64_t instantane;
    string retenu;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    uint64_t nombreElements;
    uint64_t tailleElement;
    cin >> nombreElements >> tailleElement;

    uint64_t nombreOperations;
    cin >> nombreOperations;

    vector<CoutOperation> operations;
    operations.reserve(static_cast<size_t>(nombreOperations));
    bool genres[6] = {};
    uint64_t totalInverse = 0;
    uint64_t totalInstantane = 0;
    uint64_t plusCheres = 0;

    for (uint64_t i = 0; i < nombreOperations; ++i) {
        string nom;
        cin >> nom;

        uint64_t quantite = 0;
        if (nom != "REORDONNER") {
            cin >> quantite;
        }

        const uint64_t instantane = nombreElements * tailleElement;
        uint64_t inverse = 0;
        size_t genre = 0;

        if (nom == "DEPLACER") {
            inverse = 8 + 4 * quantite;
            genre = 0;
        } else if (nom == "TOURNER") {
            inverse = 4 + 4 * quantite;
            genre = 1;
        } else if (nom == "REORDONNER") {
            inverse = 8;
            genre = 2;
        } else if (nom == "SUPPRIMER") {
            inverse = quantite * (tailleElement + 4);
            genre = 3;
            nombreElements -= quantite;
        } else if (nom == "RANGER") {
            inverse = 12 * quantite;
            genre = 4;
        } else if (nom == "AJOUTER") {
            inverse = 4 * quantite;
            genre = 5;
            nombreElements += quantite;
        }

        genres[genre] = true;
        totalInverse += inverse;
        totalInstantane += instantane;
        const string retenu = inverse < instantane ? "INVERSE" : "INSTANTANE";
        if (inverse >= instantane) {
            ++plusCheres;
        }
        operations.push_back({nom, inverse, instantane, retenu});
    }

    size_t inversesAEcrire = 0;
    for (bool present : genres) {
        if (present) {
            ++inversesAEcrire;
        }
    }

    for (const CoutOperation& operation : operations) {
        cout << operation.nom << " INVERSE " << operation.inverse
             << " INSTANTANE " << operation.instantane
             << " RETENU " << operation.retenu << '\n';
    }

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << inversesAEcrire << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << nombreElements << '\n';

    return 0;
}
