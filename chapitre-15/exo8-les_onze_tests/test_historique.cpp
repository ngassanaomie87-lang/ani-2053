#include "NkRefHistorique.h"

#include <iostream>

using namespace nkentseu;
using namespace nkref;

bool MemeItem(const NkRefItem& a, const NkRefItem& b) {
    return a.id == b.id && a.pos.x == b.pos.x && a.pos.y == b.pos.y
        && a.scale == b.scale && a.rotationDeg == b.rotationDeg
        && a.opacity == b.opacity && a.mirrorX == b.mirrorX
        && a.mirrorY == b.mirrorY && a.texW == b.texW && a.texH == b.texH
        && a.selected == b.selected && a.sourcePath == b.sourcePath;
}

bool MemeEtat(const NkRefBoard& planche, const NkVector<NkRefItem>& items, int32 active) {
    if (planche.active != active || planche.items.Size() != items.Size()) {
        return false;
    }
    for (usize i = 0; i < items.Size(); ++i) {
        if (!MemeItem(planche.items[i], items[i])) {
            return false;
        }
    }
    return true;
}

void AjouterDeuxItems(NkRefBoard& planche) {
    planche.AddItem({1.0f, 2.0f}, 32, 48, NkString("premiere.png"));
    planche.AddItem({5.0f, 6.0f}, 16, 24, NkString("deuxieme.png"));
}

void Verifier(int numero, bool reussi, bool& tousReussis) {
    std::cout << numero << (reussi ? " OK\n" : " ECHEC\n");
    tousReussis = tousReussis && reussi;
}

int main() {
    bool tousReussis = true;

    {
        NkRefHistorique historique;
        Verifier(1, !historique.PeutAnnuler() && !historique.PeutRefaire(), tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        AjouterDeuxItems(planche);
        planche.Select(0, false);
        historique.Avant(planche, 1);
        NkVector<int32> retires;
        planche.RemoveSelected(retires);
        historique.FinDuGeste();
        Verifier(2, planche.items.Size() == 1 && retires.Size() == 1
                       && retires[0] == 0 && planche.active == -1,
                 tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        AjouterDeuxItems(planche);
        planche.Select(0, false);
        historique.Avant(planche, 1);
        NkVector<int32> retires;
        planche.RemoveSelected(retires);
        historique.FinDuGeste();
        const bool annule = historique.Annuler(planche);
        Verifier(3, annule && planche.items.Size() == 2 && planche.active == 0
                       && planche.items[0].selected && planche.items[0].id == 1,
                 tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        AjouterDeuxItems(planche);
        planche.Select(0, false);
        historique.Avant(planche, 1);
        NkVector<int32> retires;
        planche.RemoveSelected(retires);
        historique.FinDuGeste();
        historique.Annuler(planche);
        const bool refait = historique.Refaire(planche);
        Verifier(4, refait && planche.items.Size() == 1 && planche.active == -1
                       && historique.PeutAnnuler(),
                 tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        planche.AddItem({0.0f, 0.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        historique.Avant(planche, 10);
        planche.MoveSelected({2.0f, 0.0f});
        historique.FinDuGeste();
        const bool annule = historique.Annuler(planche);
        Verifier(5, annule && historique.PeutRefaire(), tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        planche.AddItem({0.0f, 0.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        historique.Avant(planche, 10);
        planche.MoveSelected({2.0f, 0.0f});
        historique.FinDuGeste();
        historique.Annuler(planche);
        historique.Avant(planche, 11);
        planche.MoveSelected({1.0f, 0.0f});
        historique.FinDuGeste();
        Verifier(6, !historique.PeutRefaire(), tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        planche.AddItem({0.0f, 0.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        for (int i = 0; i < 100; ++i) {
            historique.Avant(planche, 20);
            planche.MoveSelected({1.0f, 0.0f});
        }
        historique.FinDuGeste();
        const bool annule = historique.Annuler(planche);
        Verifier(7, annule && !historique.PeutAnnuler(), tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        planche.AddItem({3.0f, 4.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        for (int i = 0; i < 100; ++i) {
            historique.Avant(planche, 20);
            planche.MoveSelected({0.25f, -0.5f});
        }
        historique.FinDuGeste();
        const bool annule = historique.Annuler(planche);
        Verifier(8, annule && planche.items[0].pos.x == 3.0f
                       && planche.items[0].pos.y == 4.0f,
                 tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        planche.AddItem({0.0f, 0.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        historique.Avant(planche, 31);
        planche.MoveSelected({1.0f, 0.0f});
        historique.FinDuGeste();
        historique.Avant(planche, 32);
        planche.MoveSelected({1.0f, 0.0f});
        historique.FinDuGeste();
        const bool deuxAnnulations = historique.Annuler(planche)
            && planche.items[0].pos.x == 1.0f
            && historique.Annuler(planche)
            && planche.items[0].pos.x == 0.0f
            && !historique.PeutAnnuler();
        Verifier(9, deuxAnnulations, tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique(2);
        planche.AddItem({0.0f, 0.0f}, 10, 10, NkString("image.png"));
        planche.Select(0, false);
        for (nkentseu::uint64 geste = 1; geste <= 3; ++geste) {
            historique.Avant(planche, geste);
            planche.MoveSelected({1.0f, 0.0f});
            historique.FinDuGeste();
        }
        const bool bornesRespectees = historique.Annuler(planche)
            && historique.Annuler(planche)
            && planche.items[0].pos.x == 1.0f
            && !historique.PeutAnnuler();
        Verifier(10, bornesRespectees, tousReussis);
    }

    {
        NkRefBoard planche;
        NkRefHistorique historique;
        AjouterDeuxItems(planche);
        planche.Select(0, false);
        planche.Select(1, true);
        planche.items[0].scale = 1.5f;
        planche.items[0].rotationDeg = 12.0f;
        planche.items[0].opacity = 0.75f;
        planche.items[0].mirrorX = true;
        planche.items[1].mirrorY = true;
        const NkVector<NkRefItem> avant = planche.items;
        const int32 activeAvant = planche.active;

        historique.Avant(planche, 41);
        planche.MoveSelected({3.0f, -2.0f});
        planche.items[0].texW = 99;
        planche.items[0].sourcePath = NkString("modifiee.png");
        planche.AddItem({8.0f, 9.0f}, 20, 30, NkString("ajoutee.png"));
        planche.Select(2, false);
        historique.FinDuGeste();
        const NkVector<NkRefItem> apres = planche.items;
        const int32 activeApres = planche.active;

        const bool allerRetour = historique.Annuler(planche)
            && MemeEtat(planche, avant, activeAvant)
            && historique.Refaire(planche)
            && MemeEtat(planche, apres, activeApres);
        Verifier(11, allerRetour, tousReussis);
    }

    if (tousReussis) {
        std::cout << "TOUS LES TESTS PASSENT\n";
    }
    return tousReussis ? 0 : 1;
}
