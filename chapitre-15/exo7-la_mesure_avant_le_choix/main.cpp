#include <cstdint>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    uint64_t taille;
    uint64_t profondeur;
    uint64_t budget;
    cin >> taille >> profondeur >> budget;

    const uint64_t parElement = taille * profondeur;
    uint64_t nombrePlanches = 0;
    uint64_t nombreElements;

    while (cin >> nombreElements) {
        const uint64_t coutOctets = parElement * nombreElements;
        const uint64_t centiemes = (coutOctets * 100 + 524288) / 1048576;

        cout << nombreElements << " COUT " << coutOctets << " MIO "
             << centiemes / 100 << '.' << setw(2) << setfill('0')
             << centiemes % 100 << setfill(' ')
             << " VERDICT " << (coutOctets <= budget ? "INSTANTANE" : "INVERSE")
             << '\n';
        ++nombrePlanches;
    }

    cout << "PLANCHES " << nombrePlanches << '\n';
    cout << "PAR_ELEMENT " << parElement << '\n';
    cout << "SEUIL " << budget / parElement << '\n';
    return 0;
}
