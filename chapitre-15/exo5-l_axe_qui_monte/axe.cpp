#include "NKRenderer/Mesh/NkDAELoader.h"

#include <iostream>

using namespace nkentseu;
using namespace nkentseu::renderer;

void Afficher(const char* nom) {
    NkGLTFMeshData maillage;
    if (!LoadDAE(NkString(nom), maillage)) {
        std::cout << nom << " : REFUSE\n";
        return;
    }

    std::cout << nom << " : " << maillage.vertices.Size() << " sommets\n";
    for (uint32 i = 0; i < maillage.vertices.Size(); ++i) {
        const NkVec3f& position = maillage.vertices[i].pos;
        std::cout << '(' << position.x << ", " << position.y << ", "
                  << position.z << ")\n";
    }
}

int main() {
    Afficher("zup.dae");
    Afficher("yup.dae");
    return 0;
}
