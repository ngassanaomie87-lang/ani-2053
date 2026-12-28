#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

static vector<uint32_t> DecoderUtf8(const string& texte) {
    vector<uint32_t> points;
    for (size_t i = 0; i < texte.size();) {
        const unsigned char premier = static_cast<unsigned char>(texte[i]);
        uint32_t point = 0xFFFD;
        size_t longueur = 1;

        if (premier < 0x80) {
            point = premier;
        } else if ((premier & 0xE0) == 0xC0 && i + 1 < texte.size()) {
            const unsigned char b1 = static_cast<unsigned char>(texte[i + 1]);
            if ((b1 & 0xC0) == 0x80) {
                point = ((premier & 0x1F) << 6) | (b1 & 0x3F);
                longueur = 2;
            }
        } else if ((premier & 0xF0) == 0xE0 && i + 2 < texte.size()) {
            const unsigned char b1 = static_cast<unsigned char>(texte[i + 1]);
            const unsigned char b2 = static_cast<unsigned char>(texte[i + 2]);
            if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80) {
                point = ((premier & 0x0F) << 12) | ((b1 & 0x3F) << 6) | (b2 & 0x3F);
                longueur = 3;
            }
        } else if ((premier & 0xF8) == 0xF0 && i + 3 < texte.size()) {
            const unsigned char b1 = static_cast<unsigned char>(texte[i + 1]);
            const unsigned char b2 = static_cast<unsigned char>(texte[i + 2]);
            const unsigned char b3 = static_cast<unsigned char>(texte[i + 3]);
            if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80 && (b3 & 0xC0) == 0x80) {
                point = ((premier & 0x07) << 18) | ((b1 & 0x3F) << 12) |
                    ((b2 & 0x3F) << 6) | (b3 & 0x3F);
                longueur = 4;
            }
        }

        points.push_back(point);
        i += longueur;
    }
    return points;
}

static uint32_t Minuscule(uint32_t point) {
    if (point >= 'A' && point <= 'Z') {
        return point + ('a' - 'A');
    }
    if ((point >= 0x00C0 && point <= 0x00D6) ||
        (point >= 0x00D8 && point <= 0x00DE)) {
        return point + 0x20;
    }
    if (point == 0x0178) {
        return 0x00FF;
    }
    if (point == 0x0152) {
        return 0x0153;
    }
    return point;
}

static bool EstCombinaison(uint32_t point) {
    return point >= 0x0300 && point <= 0x036F;
}

static uint32_t Composer(uint32_t lettre, uint32_t accent) {
    if (accent == 0x0300) {
        if (lettre == 'a') return 0x00E0;
        if (lettre == 'e') return 0x00E8;
        if (lettre == 'i') return 0x00EC;
        if (lettre == 'o') return 0x00F2;
        if (lettre == 'u') return 0x00F9;
    } else if (accent == 0x0301) {
        if (lettre == 'a') return 0x00E1;
        if (lettre == 'e') return 0x00E9;
        if (lettre == 'i') return 0x00ED;
        if (lettre == 'o') return 0x00F3;
        if (lettre == 'u') return 0x00FA;
    } else if (accent == 0x0302) {
        if (lettre == 'a') return 0x00E2;
        if (lettre == 'e') return 0x00EA;
        if (lettre == 'i') return 0x00EE;
        if (lettre == 'o') return 0x00F4;
        if (lettre == 'u') return 0x00FB;
    } else if (accent == 0x0308) {
        if (lettre == 'a') return 0x00E4;
        if (lettre == 'e') return 0x00EB;
        if (lettre == 'i') return 0x00EF;
        if (lettre == 'o') return 0x00F6;
        if (lettre == 'u') return 0x00FC;
    } else if (accent == 0x0327 && lettre == 'c') {
        return 0x00E7;
    }
    return 0;
}

static void AjouterUtf8(string& mot, uint32_t point) {
    if (point <= 0x7F) {
        mot.push_back(static_cast<char>(point));
    } else if (point <= 0x7FF) {
        mot.push_back(static_cast<char>(0xC0 | (point >> 6)));
        mot.push_back(static_cast<char>(0x80 | (point & 0x3F)));
    } else if (point <= 0xFFFF) {
        mot.push_back(static_cast<char>(0xE0 | (point >> 12)));
        mot.push_back(static_cast<char>(0x80 | ((point >> 6) & 0x3F)));
        mot.push_back(static_cast<char>(0x80 | (point & 0x3F)));
    } else {
        mot.push_back(static_cast<char>(0xF0 | (point >> 18)));
        mot.push_back(static_cast<char>(0x80 | ((point >> 12) & 0x3F)));
        mot.push_back(static_cast<char>(0x80 | ((point >> 6) & 0x3F)));
        mot.push_back(static_cast<char>(0x80 | (point & 0x3F)));
    }
}

static bool EstLettreOuChiffre(uint32_t point) {
    if ((point >= 'a' && point <= 'z') || (point >= '0' && point <= '9')) {
        return true;
    }
    if ((point >= 0x00C0 && point <= 0x00D6) ||
        (point >= 0x00D8 && point <= 0x00F6) ||
        (point >= 0x00F8 && point <= 0x02AF) ||
        (point >= 0x1E00 && point <= 0x1EFF)) {
        return true;
    }
    return false;
}

static bool EstAnnee(const string& mot) {
    return mot.size() == 4 &&
        mot[0] == '2' && mot[1] == '0' &&
        mot[2] >= '0' && mot[2] <= '9' &&
        mot[3] >= '0' && mot[3] <= '9';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const unordered_set<string> excuses = {
        "désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"
    };
    const unordered_set<string> promesses = {
        "bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"
    };
    const unordered_set<string> jargons = {
        "texture", "sérialiser", "sérialisation", "importer", "instance",
        "compiler", "pointeur", "mémoire", "bibliothèque", "shader"
    };

    size_t nombreLignes = 0;
    size_t nombreExcuses = 0;
    size_t nombrePromesses = 0;
    size_t nombreJargons = 0;
    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.find_first_not_of(" \t\r\n\v\f") == string::npos) {
            continue;
        }

        const vector<uint32_t> points = DecoderUtf8(ligne);
        vector<uint32_t> minuscules;
        for (uint32_t point : points) {
            point = Minuscule(point);
            if (EstCombinaison(point) && !minuscules.empty()) {
                const uint32_t compose = Composer(minuscules.back(), point);
                if (compose != 0) {
                    minuscules.back() = compose;
                    continue;
                }
            }
            minuscules.push_back(point);
        }

        bool excuse = false;
        bool promesse = false;
        bool jargon = false;
        string mot;
        const auto examinerMot = [&]() {
            if (mot.empty()) {
                return;
            }
            excuse = excuse || excuses.find(mot) != excuses.end();
            promesse = promesse || promesses.find(mot) != promesses.end() || EstAnnee(mot);
            jargon = jargon || jargons.find(mot) != jargons.end();
            mot.clear();
        };

        for (uint32_t point : minuscules) {
            if (EstLettreOuChiffre(point)) {
                AjouterUtf8(mot, point);
            } else if (EstCombinaison(point) && !mot.empty()) {
                AjouterUtf8(mot, point);
            } else {
                examinerMot();
            }
        }
        examinerMot();

        ++nombreLignes;
        if (excuse) ++nombreExcuses;
        if (promesse) ++nombrePromesses;
        if (jargon) ++nombreJargons;

        cout << nombreLignes;
        if (!excuse && !promesse && !jargon) {
            cout << " OK\n";
        } else {
            if (excuse) cout << " EXCUSE";
            if (promesse) cout << " PROMESSE";
            if (jargon) cout << " JARGON";
            cout << '\n';
        }
    }

    cout << "LIGNES " << nombreLignes << '\n';
    cout << "EXCUSES " << nombreExcuses << '\n';
    cout << "PROMESSES " << nombrePromesses << '\n';
    cout << "JARGONS " << nombreJargons << '\n';
    cout << "LONGUEUR " << (nombreLignes > 20 ? "TROP_LONG" : "OK") << '\n';

    string verdict;
    if (nombreLignes == 0) {
        verdict = "VIDE";
    } else if (nombreExcuses == 0 && nombrePromesses == 0 &&
               nombreJargons == 0 && nombreLignes <= 20) {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }
    cout << "VERDICT " << verdict << '\n';

    return 0;
}
