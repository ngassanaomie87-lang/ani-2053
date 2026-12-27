#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Prise {
    string nom;
    string type;
};

struct Noeud {
    string nom;
    vector<Prise> entrees;
    vector<Prise> sorties;
};

struct Lien {
    size_t source;
    size_t sortie;
    size_t cible;
    size_t entree;
    bool fautif;
};

static int TrouverPrise(const vector<Prise>& prises, const string& nom) {
    for (size_t i = 0; i < prises.size(); ++i) {
        if (prises[i].nom == nom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static bool ExisteChemin(size_t depart, size_t arrivee, const vector<Lien>& liens,
                         size_t nombreNoeuds) {
    vector<char> visites(nombreNoeuds, false);
    vector<size_t> pile(1, depart);

    while (!pile.empty()) {
        const size_t courant = pile.back();
        pile.pop_back();
        if (courant == arrivee) {
            return true;
        }
        if (visites[courant]) {
            continue;
        }
        visites[courant] = true;

        for (const Lien& lien : liens) {
            if (lien.source == courant && !visites[lien.cible]) {
                pile.push_back(lien.cible);
            }
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string politique;
    if (!(cin >> politique)) {
        return 0;
    }

    vector<Noeud> noeuds;
    unordered_map<string, size_t> indiceNoeud;
    unordered_map<string, unordered_set<string>> conversions;
    vector<Lien> liens;

    string commande;
    while (cin >> commande) {
        if (commande == "NOEUD") {
            Noeud noeud;
            cin >> noeud.nom;
            indiceNoeud[noeud.nom] = noeuds.size();
            noeuds.push_back(noeud);
        } else if (commande == "ENTREE" || commande == "SORTIE") {
            string nomNoeud;
            Prise prise;
            cin >> nomNoeud >> prise.nom >> prise.type;
            const size_t index = indiceNoeud[nomNoeud];
            if (commande == "ENTREE") {
                noeuds[index].entrees.push_back(prise);
            } else {
                noeuds[index].sorties.push_back(prise);
            }
        } else if (commande == "CONVERSION") {
            string de;
            string vers;
            cin >> de >> vers;
            conversions[de].insert(vers);
        } else if (commande == "LIER") {
            string nomSource;
            string nomSortie;
            string nomCible;
            string nomEntree;
            cin >> nomSource >> nomSortie >> nomCible >> nomEntree;

            string verdict;
            bool fautif = false;
            size_t source = 0;
            size_t cible = 0;
            int sortie = -1;
            int entree = -1;

            const auto sourceTrouvee = indiceNoeud.find(nomSource);
            const auto cibleTrouvee = indiceNoeud.find(nomCible);
            if (sourceTrouvee == indiceNoeud.end() || cibleTrouvee == indiceNoeud.end()) {
                verdict = "REFUSE NOEUD_INCONNU";
            } else {
                source = sourceTrouvee->second;
                cible = cibleTrouvee->second;

                if (source == cible) {
                    verdict = "REFUSE MEME_NOEUD";
                } else {
                    sortie = TrouverPrise(noeuds[source].sorties, nomSortie);
                    entree = TrouverPrise(noeuds[cible].entrees, nomEntree);
                    const bool sortieEstEntree =
                        TrouverPrise(noeuds[source].entrees, nomSortie) >= 0;
                    const bool entreeEstSortie =
                        TrouverPrise(noeuds[cible].sorties, nomEntree) >= 0;

                    if ((sortie < 0 && sortieEstEntree) || (entree < 0 && entreeEstSortie)) {
                        verdict = "REFUSE SENS";
                    } else if (sortie < 0 || entree < 0) {
                        verdict = "REFUSE PRISE_INCONNUE";
                    } else {
                        const string& typeSortie = noeuds[source].sorties[sortie].type;
                        const string& typeEntree = noeuds[cible].entrees[entree].type;
                        const auto conversionsDuType = conversions.find(typeSortie);
                        const bool compatible = typeSortie == typeEntree ||
                            (conversionsDuType != conversions.end() &&
                             conversionsDuType->second.find(typeEntree) != conversionsDuType->second.end());
                        fautif = !compatible;

                        if (fautif && politique == "EMPECHER") {
                            verdict = "REFUSE TYPE";
                        } else if (ExisteChemin(cible, source, liens, noeuds.size())) {
                            verdict = "REFUSE BOUCLE";
                        } else {
                            bool remplace = false;
                            for (auto lien = liens.begin(); lien != liens.end(); ++lien) {
                                if (lien->cible == cible && lien->entree == static_cast<size_t>(entree)) {
                                    liens.erase(lien);
                                    remplace = true;
                                    break;
                                }
                            }

                            liens.push_back({source, static_cast<size_t>(sortie), cible,
                                             static_cast<size_t>(entree), fautif});
                            if (fautif && politique == "SIGNALER") {
                                verdict = "ROUGE";
                            } else {
                                verdict = "ACCEPTE";
                            }
                            if (remplace) {
                                verdict += " REMPLACE";
                            }
                        }
                    }
                }
            }

            cout << "LIER " << nomSource << ' ' << nomSortie << ' '
                 << nomCible << ' ' << nomEntree << ' ' << verdict << '\n';
        }
    }

    size_t fautifs = 0;
    for (const Lien& lien : liens) {
        if (lien.fautif) {
            ++fautifs;
        }
    }

    vector<char> ecrits(noeuds.size(), false);
    vector<size_t> ordre;
    while (ordre.size() < noeuds.size()) {
        bool progression = false;
        for (size_t i = 0; i < noeuds.size(); ++i) {
            if (ecrits[i]) {
                continue;
            }

            bool sourcesEcrites = true;
            for (const Lien& lien : liens) {
                if (lien.cible == i && !ecrits[lien.source]) {
                    sourcesEcrites = false;
                    break;
                }
            }

            if (sourcesEcrites) {
                ecrits[i] = true;
                ordre.push_back(i);
                progression = true;
            }
        }
        if (!progression) {
            break;
        }
    }

    cout << "LIENS " << liens.size() << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << (politique == "SIGNALER" ? fautifs : 0) << '\n';
    cout << "ORDRE";
    if (ordre.empty()) {
        cout << " AUCUN";
    } else {
        for (size_t index : ordre) {
            cout << ' ' << noeuds[index].nom;
        }
    }
    cout << '\n';
    cout << "EXECUTION " << (fautifs == 0 ? "OK" : "ECHEC") << '\n';

    return 0;
}
