#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <iostream>

using nkentseu::float32;

template <typename Autosave>
static long long simulerDejeuner() {
    Autosave autosave(60.0f);
    for (long long appel = 1; appel <= 3600; ++appel) {
        if (appel == 150) {
            autosave.Touch();
        }
        if (autosave.Tick(1.0f)) {
            autosave.Saved();
            return appel;
        }
    }
    return 0;
}

int main() {
    nkref::NkRefAutosave depuisSauvegarde(60.0f);
    nkref::NkRefAutosaveModif depuisModification(60.0f);

    for (int appel = 0; appel < 600; ++appel) {
        depuisSauvegarde.Tick(1.0f);
        depuisModification.Tick(1.0f);
    }

    depuisSauvegarde.Touch();
    depuisModification.Touch();
    const bool sauveImmediatement = depuisSauvegarde.Tick(1.0f);
    const bool modifImmediatement = depuisModification.Tick(1.0f);

    std::cout << "distingue : sauvegarde "
              << (sauveImmediatement ? "OK (vrai)" : "ECHEC (faux)")
              << ", modification "
              << (modifImmediatement ? "OK (vrai)" : "ECHEC (faux)") << '\n';

    const long long secoursSauvegarde =
        simulerDejeuner<nkref::NkRefAutosave>();
    const long long secoursModification =
        simulerDejeuner<nkref::NkRefAutosaveModif>();
    const long long fenetreSauvegarde = secoursSauvegarde - 150;
    const long long fenetreModification = secoursModification - 150;

    std::cout << "depuis la sauvegarde : touche 150, secours "
              << secoursSauvegarde << ", fenetre " << fenetreSauvegarde
              << ", avant le depart : "
              << (secoursSauvegarde <= 170 ? "oui" : "non") << '\n';
    std::cout << "depuis la modification : touche 150, secours "
              << secoursModification << ", fenetre " << fenetreModification
              << ", avant le depart : "
              << (secoursModification <= 170 ? "oui" : "non") << '\n';

    return 0;
}
