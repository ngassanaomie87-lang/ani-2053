#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Evenement {
    long long seconde;
    string quoi;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    string mode;
    cin >> etiquette >> mode;

    long long intervalle;
    cin >> etiquette >> intervalle;

    string document;
    cin >> etiquette >> document;

    vector<Evenement> evenements;
    Evenement evenement;
    while (cin >> evenement.seconde >> evenement.quoi) {
        evenements.push_back(evenement);
    }

    string cheminCourant = document;
    long long totalChangements = 0;
    long long changementsDocument = 0;
    long long tempsEcoule = 0;
    bool change = false;
    bool etoile = false;
    bool termine = false;
    long long secondeFin = 0;
    vector<string> ecritures;

    auto enregistrer = [&](long long seconde, const string& type,
                           const string& chemin) {
        ecritures.push_back(to_string(seconde) + " " + type + " " + chemin +
                            " " + to_string(totalChangements));
        if (chemin == document) {
            changementsDocument = totalChangements;
        }
    };

    auto avancerTicks = [&](long long nombreTicks, long long derniereSeconde) {
        if (nombreTicks <= 0) {
            return;
        }

        if (change && tempsEcoule + nombreTicks >= intervalle) {
            const long long ticksJusquaSauvegarde = intervalle - tempsEcoule;
            const long long secondeSauvegarde =
                derniereSeconde + ticksJusquaSauvegarde;
            const string cheminSecours = cheminCourant + ".auto";
            enregistrer(secondeSauvegarde, "AUTO", cheminSecours);
            change = false;
            tempsEcoule = 0;

            if (mode == "NAIF") {
                cheminCourant = cheminSecours;
                etoile = false;
            }

            tempsEcoule = nombreTicks - ticksJusquaSauvegarde;
        } else {
            tempsEcoule += nombreTicks;
        }
    };

    long long derniereSecondeTraitee = 0;
    size_t index = 0;
    while (index < evenements.size() && !termine) {
        const long long seconde = evenements[index].seconde;
        if (seconde > derniereSecondeTraitee + 1) {
            const long long ticksAvant =
                seconde - 1 - derniereSecondeTraitee;
            avancerTicks(ticksAvant, derniereSecondeTraitee);
            derniereSecondeTraitee = seconde - 1;
        }

        while (index < evenements.size() &&
               evenements[index].seconde == seconde) {
            const string& quoi = evenements[index].quoi;
            ++index;

            if (quoi == "FIN") {
                termine = true;
                secondeFin = seconde;
                break;
            }
            if (quoi == "CHANGE") {
                ++totalChangements;
                change = true;
                etoile = true;
            } else if (quoi == "CTRL_S") {
                enregistrer(seconde, "MANUEL", cheminCourant);
                change = false;
                etoile = false;
                tempsEcoule = 0;
            }
        }

        if (!termine) {
            if (seconde >= 1) {
                avancerTicks(1, seconde - 1);
            }
            derniereSecondeTraitee = seconde;
        }
    }

    for (const string& ecriture : ecritures) {
        cout << ecriture << '\n';
    }
    cout << "FIN " << secondeFin << '\n';
    cout << "CHEMIN_COURANT " << cheminCourant << '\n';
    cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
    cout << "DOCUMENT " << changementsDocument << " SUR "
         << totalChangements << '\n';
    cout << "HORS_DOCUMENT "
         << totalChangements - changementsDocument << '\n';
    return 0;
}
