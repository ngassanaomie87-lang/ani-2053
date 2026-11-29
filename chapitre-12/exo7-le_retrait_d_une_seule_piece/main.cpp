#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Modification {
    string nom;
    long long lignes = 0;
    long long contacts = 0;
    long long touchees = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Modification> modifications;
    string ligne;
    int modificationCourante = -1;
    bool fichierExistant = false;
    bool blocOuvert = false;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        if (ligne.compare(0, 5, "PATCH") == 0) {
            istringstream entree(ligne);
            string commande;
            Modification modification;
            entree >> commande >> modification.nom;
            modifications.push_back(modification);
            modificationCourante = static_cast<int>(modifications.size()) - 1;
            fichierExistant = false;
            blocOuvert = false;
        } else if (ligne.compare(0, 7, "FICHIER") == 0) {
            istringstream entree(ligne);
            string commande;
            string nomFichier;
            string etat;
            entree >> commande >> nomFichier >> etat;
            fichierExistant = etat == "EXISTANT";
            blocOuvert = false;
        } else if (modificationCourante >= 0) {
            const char signe = ligne[0];
            Modification& modification =
                modifications[static_cast<size_t>(modificationCourante)];

            if (signe == '+' || signe == '-') {
                ++modification.lignes;
                if (fichierExistant) {
                    if (!blocOuvert) {
                        ++modification.contacts;
                        blocOuvert = true;
                    }
                    if (signe == '-') {
                        ++modification.touchees;
                    }
                }
            } else if (signe == '=') {
                blocOuvert = false;
            }
        }
    }

    if (modifications.empty()) {
        cout << "AUCUN\n";
        return 0;
    }

    size_t plusSur = 0;
    size_t plusCourt = 0;

    for (size_t i = 0; i < modifications.size(); ++i) {
        const Modification& modification = modifications[i];
        const long long risque = modification.contacts + modification.touchees;
        const char* verdict = modification.touchees == 0
            ? "AJOUT"
            : "MODIFICATION";

        cout << modification.nom
             << " LIGNES " << modification.lignes
             << " CONTACTS " << modification.contacts
             << " TOUCHEES " << modification.touchees
             << " RISQUE " << risque
             << " VERDICT " << verdict << '\n';

        const Modification& meilleureSecurite = modifications[plusSur];
        if (risque < meilleureSecurite.contacts + meilleureSecurite.touchees) {
            plusSur = i;
        }
        if (modification.lignes < modifications[plusCourt].lignes) {
            plusCourt = i;
        }
    }

    cout << "LE_PLUS_SUR " << modifications[plusSur].nom << '\n';
    cout << "LE_PLUS_COURT " << modifications[plusCourt].nom << '\n';
    return 0;
}
