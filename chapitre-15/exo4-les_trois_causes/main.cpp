#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t nombrePertes;
    cin >> nombrePertes;

    size_t formats = 0;
    size_t exportateurs = 0;
    size_t chargeurs = 0;
    size_t inexpliques = 0;
    size_t aVerifier = 0;
    size_t questionsTotales = 0;

    for (size_t i = 0; i < nombrePertes; ++i) {
        string propriete;
        string r1;
        string r2;
        string r3;
        cin >> propriete >> r1 >> r2 >> r3;

        string cause;
        string action;
        size_t questions = 0;

        if (r1 != "OUI") {
            questions = 1;
            if (r1 == "NON") {
                cause = "FORMAT";
                action = "CHANGER_DE_FORMAT";
                ++formats;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LA_NORME";
                ++aVerifier;
            }
        } else if (r2 != "OUI") {
            questions = 2;
            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                ++exportateurs;
            } else {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                ++aVerifier;
            }
        } else if (r3 != "OUI") {
            questions = 3;
            if (r3 == "NON") {
                cause = "CHARGEUR";
                action = "CORRIGER_LE_CHARGEUR";
                ++chargeurs;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LE_CHARGEUR";
                ++aVerifier;
            }
        } else {
            questions = 3;
            cause = "INEXPLIQUE";
            action = "CHERCHER_AILLEURS";
            ++inexpliques;
        }

        questionsTotales += questions;
        cout << propriete << ' ' << cause << ' ' << action << ' '
             << questions << '\n';
    }

    cout << "FORMAT " << formats << '\n';
    cout << "EXPORTATEUR " << exportateurs << '\n';
    cout << "CHARGEUR " << chargeurs << '\n';
    cout << "INEXPLIQUE " << inexpliques << '\n';
    cout << "A_VERIFIER " << aVerifier << '\n';
    cout << "QUESTIONS " << questionsTotales << '\n';
    cout << "CHARGEUR_HORS_DE_CAUSE " << formats + exportateurs << '\n';

    return 0;
}
