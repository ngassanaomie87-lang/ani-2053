#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Sprite {
    string nom;
    long long x;
    long long y;
    long long largeur;
    long long hauteur;
    int miroirX;
    int miroirY;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    string moteur;
    cin >> etiquette >> moteur;

    size_t nombreSprites;
    cin >> nombreSprites;

    vector<Sprite> sprites;
    sprites.reserve(nombreSprites);
    for (size_t i = 0; i < nombreSprites; ++i) {
        Sprite sprite;
        cin >> sprite.nom >> sprite.x >> sprite.y >> sprite.largeur
            >> sprite.hauteur >> sprite.miroirX >> sprite.miroirY;
        sprites.push_back(sprite);
    }

    long long echecs = 0;
    long long aveugles = 0;

    for (const Sprite& sprite : sprites) {
        const long long attenduU0 =
            sprite.miroirX ? sprite.x + sprite.largeur : sprite.x;
        const long long attenduU1 =
            sprite.miroirX ? sprite.x : sprite.x + sprite.largeur;
        const long long attenduV0 =
            sprite.miroirY ? sprite.y + sprite.hauteur : sprite.y;
        const long long attenduV1 =
            sprite.miroirY ? sprite.y : sprite.y + sprite.hauteur;

        const bool corrige = moteur == "AVEC_CORRECTION";
        const long long u0 = corrige ? attenduU0 : sprite.x;
        const long long v0 = corrige ? attenduV0 : sprite.y;
        const long long u1 =
            corrige ? attenduU1 : sprite.x + sprite.largeur;
        const long long v1 =
            corrige ? attenduV1 : sprite.y + sprite.hauteur;

        string verdict;
        if (sprite.miroirX == 0 && sprite.miroirY == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else if (u0 == attenduU0 && v0 == attenduV0 &&
                   u1 == attenduU1 && v1 == attenduV1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            ++echecs;
        }

        cout << sprite.nom << ' ' << u0 << ' ' << v0 << ' '
             << u1 << ' ' << v1 << ' ' << verdict << '\n';
    }

    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';
    cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';
    return 0;
}
