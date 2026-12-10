#include "studentas.h"

#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
bool patikrinti(bool salyga, const char* aprasymas) {
    if (salyga)
        return true;

    std::cerr << "Nepavyko: " << aprasymas << '\n';
    return false;
}
}

int main() {
    Studentas tuscias;
    if (!patikrinti(tuscias.getVardas().empty(), "numatytasis vardas") ||
        !patikrinti(tuscias.getPavarde().empty(), "numatytoji pavarde") ||
        !patikrinti(tuscias.getNd().empty(), "numatytas ND sarasas") ||
        !patikrinti(tuscias.getEgzaminas() == 0, "numatytas egzaminas") ||
        !patikrinti(!tuscias.turiEgzaminoPazymi(), "numatytoji egzamino busena"))
        return 1;

    std::istringstream eilute("Ada Lovelace 8 9 10");
    Studentas nuskaitytas(eilute);
    if (!patikrinti(nuskaitytas.getVardas() == "Ada", "nuskaitytas vardas") ||
        !patikrinti(nuskaitytas.getPavarde() == "Lovelace", "nuskaityta pavarde") ||
        !patikrinti(nuskaitytas.getNd() == std::vector<int>({8, 9}), "ND atskirti nuo egzamino") ||
        !patikrinti(nuskaitytas.getEgzaminas() == 10, "paskutinis pazymys yra egzaminas") ||
        !patikrinti(nuskaitytas.turiEgzaminoPazymi(), "nuskaitytas egzaminas pazymetas"))
        return 2;

    std::istringstream bePazymiu("Grace Hopper");
    Studentas nenuskaitytas(bePazymiu);
    if (!patikrinti(!nenuskaitytas.turiEgzaminoPazymi(), "eilute be pazymiu atpazinta"))
        return 3;

    tuscias.setNd({1, 2, 3});
    tuscias.setEgzaminas(8);
    tuscias.generuotiPazymius(4);
    if (!patikrinti(tuscias.getNd().size() == 4, "generavimas pakeicia ankstesnius ND") ||
        !patikrinti(tuscias.getEgzaminas() >= 1 && tuscias.getEgzaminas() <= 10,
                    "generuotas egzamino pazymys galiojantis") ||
        !patikrinti(tuscias.turiEgzaminoPazymi(), "generuotas egzaminas pazymetas"))
        return 4;
    for (int pazymys : tuscias.getNd()) {
        if (!patikrinti(pazymys >= 1 && pazymys <= 10, "generuotas ND pazymys galiojantis"))
            return 5;
    }

    tuscias.generuotiPazymius(2);
    if (!patikrinti(tuscias.getNd().size() == 2, "pakartotinis generavimas nekaupia ND"))
        return 6;

    Studentas nukopijuotas = nuskaitytas;
    Studentas perkeltas = std::move(nukopijuotas);
    Studentas priskirtas;
    priskirtas = nuskaitytas;
    Studentas perkeltuPriskyrimu;
    perkeltuPriskyrimu = std::move(priskirtas);

    std::vector<Studentas> vektorius;
    vektorius.push_back(nuskaitytas);
    vektorius.push_back(std::move(perkeltas));
    if (!patikrinti(vektorius.size() == 2 && vektorius[1].getEgzaminas() == 10,
                    "kopijavimas ir perkelimas vector konteineryje"))
        return 7;

    std::list<Studentas> sarasas;
    sarasas.push_back(nuskaitytas);
    sarasas.push_back(std::move(perkeltuPriskyrimu));
    if (!patikrinti(sarasas.size() == 2 && sarasas.back().getNd().size() == 2,
                    "kopijavimas ir perkelimas list konteineryje"))
        return 8;

    std::cout << "Visi Studentas testai sekmingi.\n";
    return 0;
}
