#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
    public:
        explicit NkRefHistorique(nkentseu::usize profondeurMax = 50)
            : mProfondeurMax(profondeurMax) {}

        void Avant(const NkRefBoard& planche, nkentseu::uint64 geste) {
            if (geste != 0 && mGesteActif && geste == mDernierGeste) {
                return;
            }

            Enregistrer(mAnnulations, planche);
            mRefaire.Clear();
            mGesteActif = geste != 0;
            mDernierGeste = geste;
        }

        void FinDuGeste() {
            mGesteActif = false;
            mDernierGeste = 0;
        }

        bool PeutAnnuler() const {
            return !mAnnulations.Empty();
        }

        bool PeutRefaire() const {
            return !mRefaire.Empty();
        }

        bool Annuler(NkRefBoard& planche) {
            FinDuGeste();
            if (mAnnulations.Empty()) {
                return false;
            }

            Enregistrer(mRefaire, planche);
            Restaurer(planche, mAnnulations);
            return true;
        }

        bool Refaire(NkRefBoard& planche) {
            FinDuGeste();
            if (mRefaire.Empty()) {
                return false;
            }

            Enregistrer(mAnnulations, planche);
            Restaurer(planche, mRefaire);
            return true;
        }

        void Vider() {
            mAnnulations.Clear();
            mRefaire.Clear();
            FinDuGeste();
        }

    private:
        struct Instantane {
            nkentseu::NkVector<NkRefItem> items;
            nkentseu::int32 active = -1;
        };

        void Enregistrer(nkentseu::NkVector<Instantane>& pile, const NkRefBoard& planche) {
            if (mProfondeurMax == 0) {
                return;
            }

            Instantane instantane;
            instantane.items = planche.items;
            instantane.active = planche.active;
            pile.PushBack(instantane);
            if (pile.Size() > mProfondeurMax) {
                pile.RemoveAt(0);
            }
        }

        void Restaurer(NkRefBoard& planche, nkentseu::NkVector<Instantane>& pile) {
            const nkentseu::usize index = pile.Size() - 1;
            planche.items = pile[index].items;
            planche.active = pile[index].active;
            pile.RemoveAt(index);
        }

        nkentseu::usize mProfondeurMax;
        nkentseu::NkVector<Instantane> mAnnulations;
        nkentseu::NkVector<Instantane> mRefaire;
        nkentseu::uint64 mDernierGeste = 0;
        bool mGesteActif = false;
};

} // namespace nkref
