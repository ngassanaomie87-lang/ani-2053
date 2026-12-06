#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string etiquette;
    int largeur, hauteur;
    cin >> etiquette >> largeur >> hauteur;

    vector<vector<long long>> texture(
        hauteur, vector<long long>(largeur));
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            cin >> texture[y][x];
        }
    }

    int nombreTests;
    cin >> nombreTests;

    int aveugles = 0;
    int echecs = 0;

    for (int test = 0; test < nombreTests; ++test) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<long long>> obtenu(
            hauteur, vector<long long>(largeur));
        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                cin >> obtenu[y][x];
            }
        }

        const bool retourneX = flip.find('X') != string::npos;
        const bool retourneY = flip.find('Y') != string::npos;
        int pixelX = -1;
        int pixelY = -1;
        long long attenduPixel = 0;

        for (int y = 0; y < hauteur && pixelX == -1; ++y) {
            for (int x = 0; x < largeur; ++x) {
                const int texelX = retourneX ? largeur - 1 - x : x;
                const int texelY = retourneY ? hauteur - 1 - y : y;
                if (texture[texelY][texelX] != texture[y][x]) {
                    pixelX = x;
                    pixelY = y;
                    attenduPixel = texture[texelY][texelX];
                    break;
                }
            }
        }

        if (pixelX == -1) {
            cout << nom << " AVEUGLE\n";
            ++aveugles;
            continue;
        }

        int differences = 0;
        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                const int texelX = retourneX ? largeur - 1 - x : x;
                const int texelY = retourneY ? hauteur - 1 - y : y;
                if (obtenu[y][x] != texture[texelY][texelX]) {
                    ++differences;
                }
            }
        }

        cout << nom << " PIXEL " << pixelX << ' ' << pixelY
             << " ATTENDU " << attenduPixel << ' ';
        if (differences == 0) {
            cout << "OK\n";
        } else {
            cout << "ECHEC " << differences << '\n';
            ++echecs;
        }
    }

    cout << "AVEUGLES " << aveugles << '\n';
    cout << "ECHECS " << echecs << '\n';
    return 0;
}
