#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int nombreDefauts;
    cin >> nombreDefauts;

    int nombreDescendre = 0;
    int nombreContourner = 0;
    int nombreChercher = 0;
    int nombreHonnetes = 0;

    for (int i = 0; i < nombreDefauts; ++i) {
        string nom, etiquette;
        string droit, temoin, genre;
        int correction, livraison, fichiers;
        string commentaire, reversible, retrait;

        cin >> nom >> etiquette >> droit >> etiquette >> temoin >> etiquette >>
            genre >> etiquette >> correction >> etiquette >> livraison >>
            etiquette >> fichiers >> etiquette >> commentaire >> etiquette >>
            reversible >> etiquette >> retrait;

        string decision;
        if (droit == "NON") {
            decision = "CONTOURNER";
        } else if (temoin == "NON") {
            decision = "CHERCHER";
        } else if (correction > livraison) {
            decision = "CONTOURNER_ET_TICKET";
        } else {
            decision = "DESCENDRE";
        }

        cout << nom << ' ' << decision;
        if (decision == "DESCENDRE") {
            ++nombreDescendre;
        } else if (decision == "CHERCHER") {
            ++nombreChercher;
        } else {
            ++nombreContourner;

            string qualite;
            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            } else if (fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            } else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                ++nombreHonnetes;
            }
            cout << ' ' << qualite;

            if (genre == "CONCEPTION") {
                cout << " ANNONCER";
            }
        }
        cout << '\n';
    }

    cout << "DESCENDRE " << nombreDescendre << '\n';
    cout << "CONTOURNER " << nombreContourner << '\n';
    cout << "CHERCHER " << nombreChercher << '\n';
    cout << "HONNETES " << nombreHonnetes << '\n';

    return 0;
}
