#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Demande {
    string format;
    string propriete;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t nombreEntrees;
    cin >> nombreEntrees;

    unordered_map<string, string> contrat;
    contrat.reserve(nombreEntrees);

    for (size_t i = 0; i < nombreEntrees; ++i) {
        string format;
        string propriete;
        string etat;
        cin >> format >> propriete >> etat;
        contrat[format + " " + propriete] = etat;
    }

    size_t nombreDemandes;
    cin >> nombreDemandes;

    vector<Demande> demandes;
    demandes.reserve(nombreDemandes);
    for (size_t i = 0; i < nombreDemandes; ++i) {
        Demande demande;
        cin >> demande.format >> demande.propriete;
        demandes.push_back(demande);
    }

    size_t portees = 0;
    size_t definitives = 0;
    size_t revisables = 0;
    size_t muettes = 0;
    vector<string> formatsADocumenter;
    unordered_set<string> formatsDejaDocumentes;

    for (const Demande& demande : demandes) {
        const string cle = demande.format + " " + demande.propriete;
        const auto entree = contrat.find(cle);
        string verdict;

        if (entree == contrat.end()) {
            verdict = "MUET";
            ++muettes;
            if (formatsDejaDocumentes.insert(demande.format).second) {
                formatsADocumenter.push_back(demande.format);
            }
        } else if (entree->second == "LU") {
            verdict = "PORTE";
            ++portees;
        } else if (entree->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        } else {
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }

        cout << demande.format << ' ' << demande.propriete << ' '
             << verdict << '\n';
    }

    cout << "PORTEES " << portees << '\n';
    cout << "DEFINITIVES " << definitives << '\n';
    cout << "REVISABLES " << revisables << '\n';
    cout << "MUETTES " << muettes << '\n';
    cout << "A_DOCUMENTER";
    if (formatsADocumenter.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& format : formatsADocumenter) {
            cout << ' ' << format;
        }
    }
    cout << '\n';

    return 0;
}
