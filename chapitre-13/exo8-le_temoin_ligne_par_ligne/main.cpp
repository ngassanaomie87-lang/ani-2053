#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Ligne {
    string auteur;
    vector<int> dependances;
    string texte;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    int nombreDefaut;
    cin >> etiquette >> nombreDefaut;

    vector<int> lignesDefaut(nombreDefaut);
    for (int& numero : lignesDefaut) {
        cin >> numero;
    }

    int nombreLignes;
    cin >> nombreLignes;
    string reste;
    getline(cin, reste);

    vector<Ligne> lignes(nombreLignes + 1);
    vector<bool> gardees(nombreLignes + 1, true);

    for (int i = 1; i <= nombreLignes; ++i) {
        string entree;
        getline(cin, entree);

        istringstream flux(entree);
        int numero, nombreDependances;
        flux >> numero >> lignes[numero].auteur >> nombreDependances;

        lignes[numero].dependances.resize(nombreDependances);
        for (int& dependance : lignes[numero].dependances) {
            flux >> dependance;
        }

        getline(flux, lignes[numero].texte);
        if (!lignes[numero].texte.empty() &&
            lignes[numero].texte.front() == ' ') {
            lignes[numero].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;
    vector<int> decisives;
    vector<bool> estDecisive(nombreLignes + 1, false);

    for (int numero = nombreLignes; numero >= 1; --numero) {
        ++essais;
        gardees[numero] = false;

        bool compile = true;
        for (int ligne = 1; ligne <= nombreLignes && compile; ++ligne) {
            if (!gardees[ligne]) {
                continue;
            }
            for (int dependance : lignes[ligne].dependances) {
                if (!gardees[dependance]) {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile) {
            gardees[numero] = true;
            ++refus;
            continue;
        }

        bool defautPresent = true;
        for (int ligneDefaut : lignesDefaut) {
            if (!gardees[ligneDefaut]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardees[numero] = true;
            decisives.push_back(numero);
            estDecisive[numero] = true;
        }
    }

    int nombreGardees = 0;
    for (int numero = 1; numero <= nombreLignes; ++numero) {
        if (gardees[numero]) {
            ++nombreGardees;
            cout << numero << ' ' << lignes[numero].texte << '\n';
        }
    }

    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';
    cout << "DECISIVES";
    for (int numero = 1; numero <= nombreLignes; ++numero) {
        if (estDecisive[numero]) {
            cout << ' ' << numero;
        }
    }
    cout << '\n';

    int plusPetiteLigneApp = nombreLignes + 1;
    for (int numero : decisives) {
        if (lignes[numero].auteur == "APP" && numero < plusPetiteLigneApp) {
            plusPetiteLigneApp = numero;
        }
    }

    if (plusPetiteLigneApp <= nombreLignes) {
        cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteLigneApp << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}