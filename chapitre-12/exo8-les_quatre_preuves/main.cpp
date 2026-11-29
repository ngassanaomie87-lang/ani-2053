#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string label;
    long long warningsBefore;
    long long warningsAfter;
    cin >> label >> warningsBefore >> warningsAfter;

    long long testCount;
    long long failedTests;
    cin >> label >> testCount >> failedTests;

    int height;
    int width;
    cin >> label >> height >> width;

    vector<string> before(static_cast<size_t>(height));
    vector<string> after(static_cast<size_t>(height));
    for (string& row : before) {
        cin >> row;
    }
    for (string& row : after) {
        cin >> row;
    }

    string usage;
    cin >> label >> usage;

    long long differingPixels = 0;
    int firstDifferentRow = 0;
    int firstDifferentColumn = 0;
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            if (before[static_cast<size_t>(row)][static_cast<size_t>(column)] !=
                after[static_cast<size_t>(row)][static_cast<size_t>(column)]) {
                ++differingPixels;
                if (firstDifferentRow == 0) {
                    firstDifferentRow = row + 1;
                    firstDifferentColumn = column + 1;
                }
            }
        }
    }

    vector<string> results(4);
    int failedProof = 0;
    long long cost = 0;

    cost += 30;
    if (warningsAfter <= warningsBefore) {
        results[0] = "1 COMPILATION OK";
    } else {
        failedProof = 1;
        results[0] = "1 COMPILATION ECHEC +" +
                     to_string(warningsAfter - warningsBefore);
    }

    if (failedProof == 0) {
        cost += 60;
        if (testCount == 0) {
            failedProof = 2;
            results[1] = "2 TESTS ECHEC AUCUN_TEST";
        } else if (failedTests > 0) {
            failedProof = 2;
            results[1] = "2 TESTS ECHEC " + to_string(failedTests);
        } else {
            results[1] = "2 TESTS OK " + to_string(testCount);
        }
    }

    if (failedProof == 0) {
        cost += 180;
        if (differingPixels == 0) {
            results[2] = "3 CAPTURES OK";
        } else {
            failedProof = 3;
            results[2] = "3 CAPTURES ECHEC " +
                         to_string(differingPixels) + " " +
                         to_string(firstDifferentRow) + " " +
                         to_string(firstDifferentColumn);
        }
    }

    if (failedProof == 0) {
        cost += 600;
        if (usage == "RAS") {
            results[3] = "4 USAGE OK";
        } else {
            failedProof = 4;
            results[3] = "4 USAGE ECHEC";
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (results[static_cast<size_t>(i)].empty()) {
            const char* name = i == 1 ? "TESTS" : i == 2 ? "CAPTURES" : "USAGE";
            results[static_cast<size_t>(i)] =
                to_string(i + 1) + " " + name + " NON_JOUEE";
        }
        cout << results[static_cast<size_t>(i)] << '\n';
    }

    cout << "COUT " << cost << '\n';
    if (failedProof == 0) {
        cout << "VERDICT RIEN_CASSE\n";
    } else {
        cout << "VERDICT CASSE " << failedProof << '\n';
    }
    return 0;
}
