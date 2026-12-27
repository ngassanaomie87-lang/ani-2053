#include "NKGraph/NkGraphDocument.h"

#include <cstring>
#include <iostream>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::graph;

static float LireEntree(const NkGraphDocument& document, const NkEvalStep& etape,
                        const NkEvalInput& entree, const std::vector<float>& sorties) {
    const NkNodeGraph& graphe = document.GraphAt(etape.graph);
    const NkNode* noeud = graphe.Find(etape.node);
    const NkSocket& socket = noeud->sockets[static_cast<uint32>(entree.dstSocket)];

    if (entree.srcStep != NK_EVAL_NO_SOURCE) {
        return sorties[entree.srcStep];
    }

    const NkGraphValue* defaut = graphe.SocketDefault(etape.node, socket.name.CStr(), NkSocketDir::Input);
    return defaut && !defaut->numbers.Empty() ? defaut->numbers[0] : 0.0f;
}

static float EvaluerAffichage(const NkGraphDocument& document, const NkEvalPlan& plan) {
    std::vector<float> sorties(plan.Size(), 0.0f);
    float affiche = 0.0f;

    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep& etape = plan.steps[i];
        const NkNode* noeud = document.GraphAt(etape.graph).Find(etape.node);
        if (!noeud) {
            continue;
        }

        if (std::strcmp(noeud->type.CStr(), "addition") == 0) {
            float a = 0.0f;
            float b = 0.0f;
            for (uint32 j = 0; j < etape.inputs.Size(); ++j) {
                const NkEvalInput& entree = etape.inputs[j];
                const NkSocket& socket = noeud->sockets[static_cast<uint32>(entree.dstSocket)];
                if (std::strcmp(socket.name.CStr(), "A") == 0) {
                    a = LireEntree(document, etape, entree, sorties);
                } else if (std::strcmp(socket.name.CStr(), "B") == 0) {
                    b = LireEntree(document, etape, entree, sorties);
                }
            }
            sorties[i] = a + b;
        } else if (std::strcmp(noeud->type.CStr(), "afficher") == 0) {
            for (uint32 j = 0; j < etape.inputs.Size(); ++j) {
                const NkEvalInput& entree = etape.inputs[j];
                const NkSocket& socket = noeud->sockets[static_cast<uint32>(entree.dstSocket)];
                if (std::strcmp(socket.name.CStr(), "texte") == 0) {
                    affiche = LireEntree(document, etape, entree, sorties);
                }
            }
        }
    }

    return affiche;
}

static float CalculerAdditionSeule(const NkNodeGraph& graphe, NkNodeId addition) {
    const NkGraphValue* defautA = graphe.SocketDefault(addition, "A", NkSocketDir::Input);
    const NkGraphValue* defautB = graphe.SocketDefault(addition, "B", NkSocketDir::Input);
    const float a = defautA && !defautA->numbers.Empty() ? defautA->numbers[0] : 0.0f;
    const float b = defautB && !defautB->numbers.Empty() ? defautB->numbers[0] : 0.0f;
    return a + b;
}

int main() {
    NkGraphDocument document;
    const uint32 racine = document.AddGraph("racine");
    document.SetRoot(racine);
    NkNodeGraph& graphe = document.GraphAt(racine);

    const NkTypeId reel = graphe.RegisterType("reel");
    const NkTypeId texte = graphe.RegisterType("texte");

    const NkNodeId evenement = graphe.AddNode("evenement");
    const NkNodeId addition = graphe.AddNode("addition");
    const NkNodeId afficher = graphe.AddNode("afficher");

    graphe.AddSocket(evenement, "apres", reel, NkSocketDir::Output, NkSocketFamily::Exec);
    graphe.AddSocket(addition, "A", reel, NkSocketDir::Input);
    graphe.AddSocket(addition, "B", reel, NkSocketDir::Input);
    graphe.AddSocket(addition, "resultat", reel, NkSocketDir::Output);
    graphe.SetSocketDefault(addition, "A", NkSocketDir::Input, NkValueReal(reel, 2.0f));
    graphe.SetSocketDefault(addition, "B", NkSocketDir::Input, NkValueReal(reel, 3.0f));
    graphe.AddSocket(afficher, "avant", texte, NkSocketDir::Input, NkSocketFamily::Exec);
    graphe.AddSocket(afficher, "texte", texte, NkSocketDir::Input);

    const NkLinkError lienExec = graphe.Connect(evenement, "apres", afficher, "avant");
    const NkLinkError lienDonnee = graphe.Connect(addition, "resultat", afficher, "texte");
    NkEvalPlan plan;
    const NkPlanError erreurPlan = document.BuildPlan(plan);

    std::cout << "Connect apres -> avant : " << NkLinkErrorName(lienExec) << '\n';
    std::cout << "Connect resultat -> texte : " << NkLinkErrorName(lienDonnee) << '\n';
    std::cout << "BuildPlan : " << NkPlanErrorName(erreurPlan) << '\n';
    std::cout << "Etapes : " << plan.Size() << '\n';
    std::cout << "par le graphe : " << EvaluerAffichage(document, plan) << '\n';
    std::cout << "addition seule : " << CalculerAdditionSeule(graphe, addition) << '\n';

    graphe.AllowConversion(reel, texte);
    const NkLinkError lienApresCorrection = graphe.Connect(addition, "resultat", afficher, "texte");
    const NkPlanError erreurPlanCorrige = document.BuildPlan(plan);
    std::cout << "Connect resultat -> texte apres correction : "
              << NkLinkErrorName(lienApresCorrection) << '\n';
    std::cout << "BuildPlan apres correction : " << NkPlanErrorName(erreurPlanCorrige) << '\n';
    std::cout << "Etapes apres correction : " << plan.Size() << '\n';
    std::cout << "apres correction : " << EvaluerAffichage(document, plan) << '\n';

    return 0;
}
