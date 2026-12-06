#include <iostream>
#include <string>

using namespace std;

struct Point {
    long long x;
    long long y;
};

Point projeter(Point point, long long centreX, long long centreY,
               long long zoom, long long demiLargeur, long long demiHauteur) {
    return {(point.x - centreX) * zoom + demiLargeur,
            (point.y - centreY) * zoom + demiHauteur};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    long long largeur, hauteur;
    cin >> etiquette >> largeur >> hauteur;

    long long centreX, centreY, zoom;
    cin >> etiquette >> centreX >> centreY >> etiquette >> zoom;

    int nombreObjets;
    cin >> nombreObjets;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < nombreObjets; ++i) {
        string nom, genre;
        long long x, y;
        cin >> nom >> genre >> x >> y;

        const Point position{x, y};
        const Point projetee = projeter(position, centreX, centreY, zoom,
                                        largeur / 2, hauteur / 2);

        Point avant;
        Point apres;
        Point voulu;

        if (genre == "MONDE") {
            avant = position;
            apres = projetee;
            voulu = projetee;
        } else if (genre == "MAIN") {
            avant = projetee;
            apres = projeter(projetee, centreX, centreY, zoom, largeur / 2,
                             hauteur / 2);
            voulu = projetee;
        } else {
            avant = position;
            apres = projeter(position, centreX, centreY, zoom, largeur / 2,
                             hauteur / 2);
            voulu = position;
        }

        const bool justeAvant = avant.x == voulu.x && avant.y == voulu.y;
        const bool justeApres = apres.x == voulu.x && apres.y == voulu.y;

        string statut;
        if (justeAvant && justeApres) {
            statut = "INTACT";
            ++intacts;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            ++repares;
        } else {
            statut = "CASSE";
            ++casses;
        }

        cout << nom << " AVANT " << avant.x << ' ' << avant.y << " APRES "
             << apres.x << ' ' << apres.y << ' ' << statut << '\n';
    }

    cout << "REPARES " << repares << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';
    return 0;
}
