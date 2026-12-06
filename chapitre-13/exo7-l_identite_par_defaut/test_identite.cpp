#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

#include <cmath>
#include <cstdio>

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

struct Mesure {
    float32 ecartMaximal;
    unsigned long long pointsExacts;
    unsigned long long nombrePoints;
};

static void Projeter(const float32 matrice[16], float32 x, float32 y,
                     float32 vx, float32 vy, float32 vw, float32 vh,
                     float32& px, float32& py) {
    const float32 nx =
        matrice[0] * x + matrice[4] * y + matrice[12];
    const float32 ny =
        matrice[1] * x + matrice[5] * y + matrice[13];

    px = vx + (nx + 1.0f) * 0.5f * vw;
    py = vy + (1.0f - ny) * 0.5f * vh;
}

static Mesure Mesurer(const NkView2D& vue, int largeur, int hauteur) {
    float32 matrice[16];
    vue.ToProjectionMatrix(matrice);

    Mesure mesure = {0.0f, 0, 0};
    for (int y = 0; y <= hauteur; ++y) {
        for (int x = 0; x <= largeur; ++x) {
            float32 px, py;
            Projeter(matrice, static_cast<float32>(x),
                     static_cast<float32>(y), 0.0f, 0.0f,
                     static_cast<float32>(largeur),
                     static_cast<float32>(hauteur), px, py);

            const float32 ecartX =
                std::fabs(px - static_cast<float32>(x));
            const float32 ecartY =
                std::fabs(py - static_cast<float32>(y));
            const float32 ecart = ecartX > ecartY ? ecartX : ecartY;

            if (ecart > mesure.ecartMaximal) {
                mesure.ecartMaximal = ecart;
            }
            if (ecartX == 0.0f && ecartY == 0.0f) {
                ++mesure.pointsExacts;
            }
            ++mesure.nombrePoints;
        }
    }
    return mesure;
}

static NkView2D VueParDefaut(int largeur, int hauteur) {
    NkView2D vue;
    vue.center.x = static_cast<float32>(largeur) * 0.5f;
    vue.center.y = static_cast<float32>(hauteur) * 0.5f;
    vue.size.x = static_cast<float32>(largeur);
    vue.size.y = static_cast<float32>(hauteur);
    return vue;
}

int main() {
    const int tailles[][2] = {
        {800, 600},
        {1280, 720},
        {1920, 1080},
        {333, 217},
    };

    bool tousPassent = true;
    for (const auto& taille : tailles) {
        const int largeur = taille[0];
        const int hauteur = taille[1];
        const Mesure mesure =
            Mesurer(VueParDefaut(largeur, hauteur), largeur, hauteur);
        const bool passe = mesure.ecartMaximal < 0.001f;
        tousPassent = tousPassent && passe;

        std::printf(
            "identite %dx%d : ecart max %.9g pixel, %llu exacts sur %llu %s\n",
            largeur, hauteur, static_cast<double>(mesure.ecartMaximal),
            mesure.pointsExacts, mesure.nombrePoints, passe ? "OK" : "ECHEC");
    }

    NkView2D vueZoomee = VueParDefaut(800, 600);
    vueZoomee.size.x = 400.0f;
    vueZoomee.size.y = 300.0f;
    const Mesure temoin = Mesurer(vueZoomee, 800, 600);
    const bool temoinPasse = temoin.ecartMaximal > 1.0f;
    tousPassent = tousPassent && temoinPasse;
    std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
                static_cast<double>(temoin.ecartMaximal),
                temoinPasse ? "OK" : "ECHEC");

    if (tousPassent) {
        std::puts("TOUS LES TESTS PASSENT");
    } else {
        std::puts("AU MOINS UN TEST ECHOUE");
    }
    return tousPassent ? 0 : 1;
}
