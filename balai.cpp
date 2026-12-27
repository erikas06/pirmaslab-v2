#include "balai.h"

#include <algorithm>
#include <numeric>
#include <vector>

extern "C" double apskaiciuotiGalutiniBala(
    const int* namuDarbai,
    std::size_t kiekis,
    int egzaminoPazymys,
    int naudotiMediana) {
    if (namuDarbai == nullptr || kiekis == 0 || egzaminoPazymys < 1 || egzaminoPazymys > 10) {
        return -1.0;
    }

    double namuDarbaiRezultatas = 0.0;
    if (naudotiMediana == 0) {
        namuDarbaiRezultatas = static_cast<double>(
            std::accumulate(namuDarbai, namuDarbai + kiekis, 0)) / kiekis;
    } else {
        std::vector<int> surikiuoti(namuDarbai, namuDarbai + kiekis);
        std::sort(surikiuoti.begin(), surikiuoti.end());
        const std::size_t vidurys = kiekis / 2;
        namuDarbaiRezultatas = kiekis % 2 == 1
            ? surikiuoti[vidurys]
            : (surikiuoti[vidurys - 1] + surikiuoti[vidurys]) / 2.0;
    }

    return 0.4 * namuDarbaiRezultatas + 0.6 * egzaminoPazymys;
}
