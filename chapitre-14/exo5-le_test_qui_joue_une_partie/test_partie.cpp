#include "Dames/NkDamesRegles.h"
#include <iostream>

using namespace nkentseu;
using namespace nkentseu::jeux;

struct Resultat {
    int32 coups, blancs, noirs;
    NkDamesCamp gagnant;
    bool valide;
};

Resultat jouer() {
    NkDamesPartie partie;
    NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
    int32 nombre = 0;
    while (!partie.EstTerminee(gagnant)) {
        if (nombre >= 1000) return {nombre, 0, 0, gagnant, false};
        NkVector<NkDamesCoup> coups;
        partie.CoupsLegaux(coups);
        if (coups.Size() == 0 || !partie.Jouer(coups[0])) return {nombre, 0, 0, gagnant, false};
        ++nombre;
    }
    NkVector<NkDamesCoup> restants;
    partie.CoupsLegaux(restants);
    return {nombre, partie.CompterPieces(NkDamesCamp::NK_BLANC), partie.CompterPieces(NkDamesCamp::NK_NOIR),
            gagnant, restants.Size() == 0 && gagnant != partie.Trait()};
}

int main() {
    const Resultat a = jouer(), b = jouer();
    const bool identique = a.valide && b.valide && a.coups == b.coups && a.blancs == b.blancs &&
                           a.noirs == b.noirs && a.gagnant == b.gagnant;
    if (a.valide) {
        std::cout << "partie : " << a.coups << " coups, blancs " << a.blancs << " pieces, noirs " << a.noirs
                  << " pieces, gagnant " << (a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR") << " OK\n";
    } else std::cout << "ECHEC\n";
    std::cout << "rejouee : " << (identique ? "identique OK" : "differente ECHEC") << '\n';
    if (identique) std::cout << "TOUS LES TESTS PASSENT\n";
    return identique ? 0 : 1;
}
