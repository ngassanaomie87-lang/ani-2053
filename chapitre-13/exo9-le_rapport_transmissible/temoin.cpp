#include "NKThreading/NkSemaphore.h"
#include "NKThreading/NkThreadPool.h"

#include <iostream>

using namespace nkentseu::threading;

void Essai(bool bassePremiere) {
    NkThreadPool pool(1u);
    NkSemaphore feu(0u);
    char ordre[2] = {'?', '?'};
    int prochain = 0;
    pool.Enqueue([&feu]() { feu.Acquire(); });
    auto basse = [&ordre, &prochain]() { ordre[prochain++] = 'B'; };
    auto haute = [&ordre, &prochain]() { ordre[prochain++] = 'H'; };
    if (bassePremiere) {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, +2);
    } else {
        pool.EnqueuePriority(haute, +2);
        pool.EnqueuePriority(basse, -2);
    }
    static_cast<void>(feu.Release());
    pool.Join();
    const char* premier = ordre[0] == 'H' ? "haute" : "basse";
    const char* second = ordre[1] == 'H' ? "haute" : "basse";
    const bool ok = ordre[0] == 'H' && ordre[1] == 'B';
    std::cout << (bassePremiere ? "basse soumise en premier"
                                : "haute soumise en premier")
              << " : obtenu " << premier << " puis " << second
              << ", attendu haute puis basse " << (ok ? "OK" : "ECHEC")
              << '\n';
}

int main() {
    Essai(true);
    Essai(false);
    return 0;
}
