#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Defaut {
    string nom;
    string arrive;
    string lu;
    string ailleurs;
    string temoin;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    long long couts[4];
    cin >> etiquette >> couts[0] >> couts[1] >> couts[2] >> couts[3];

    size_t nombreDefauts;
    cin >> nombreDefauts;

    vector<Defaut> defauts;
    defauts.reserve(nombreDefauts);
    for (size_t i = 0; i < nombreDefauts; ++i) {
        Defaut defaut;
        cin >> defaut.nom >> etiquette >> defaut.arrive
            >> etiquette >> defaut.lu
            >> etiquette >> defaut.ailleurs
            >> etiquette >> defaut.temoin;
        defauts.push_back(defaut);
    }

    long long chezVous = 0;
    long long enDessous = 0;
    long long minutesTotal = 0;
    vector<string> plusDuneHeure;

    for (const Defaut& defaut : defauts) {
        size_t questions = 1;
        long long minutes = couts[0];
        string etage;

        if (defaut.arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            questions = 2;
            minutes += couts[1];
            if (defaut.lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                questions = 3;
                minutes += couts[2];
                if (defaut.ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    questions = 4;
                    minutes += couts[3];
                    etage = defaut.temoin == "REPRODUIT"
                        ? "EN_DESSOUS"
                        : "CHEZ_VOUS";
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            ++chezVous;
        } else {
            ++enDessous;
        }
        minutesTotal += minutes;
        if (minutes > 60) {
            plusDuneHeure.push_back(defaut.nom);
        }

        cout << defaut.nom << ' ' << etage << ' '
             << questions << ' ' << minutes << '\n';
    }

    cout << "CHEZ_VOUS " << chezVous << '\n';
    cout << "EN_DESSOUS " << enDessous << '\n';
    cout << "MINUTES " << minutesTotal << '\n';
    cout << "PLUS_D_UNE_HEURE";
    if (plusDuneHeure.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : plusDuneHeure) {
            cout << ' ' << nom;
        }
    }
    cout << '\n';
    return 0;
}
