#include "studentas.h"
#include "zmogus.h"

#include <fstream>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include <type_traits>

static_assert(std::is_abstract_v<Žmogus>, "Žmogus turi buti abstrakti klase");
static_assert(!std::is_default_constructible_v<Žmogus>, "Žmogus objekto kurti negalima");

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

    std::istringstream irasuSrautas(
        "Ada Lovelace 8 9 10\nGrace Hopper 7 6 8\n");
    Studentas pirmasIrasas;
    Studentas antrasIrasas;
    if (!patikrinti(static_cast<bool>(irasuSrautas >> pirmasIrasas >> antrasIrasas),
                    "operator>> nuskaito kelis eiluciu irasus") ||
        !patikrinti(antrasIrasas.getVardas() == "Grace" &&
                    antrasIrasas.getNd() == std::vector<int>({7, 6}) &&
                    antrasIrasas.getEgzaminas() == 8,
                    "operator>> atskiria ND ir egzamino pazymi"))
        return 3;

    std::ostringstream isvedimoSrautas;
    isvedimoSrautas << pirmasIrasas;
    if (!patikrinti(isvedimoSrautas.str() == "Ada Lovelace 8 9 10",
                    "operator<< suformuoja duomenu eilute"))
        return 4;

    std::ostringstream polimorfinisSrautas;
    const Žmogus& asmuo = pirmasIrasas;
    polimorfinisSrautas << asmuo;
    if (!patikrinti(polimorfinisSrautas.str() == isvedimoSrautas.str(),
                    "abstrakti bazine klase isveda Studentas duomenis polimorfiskai"))
        return 4;

    const std::string bandomojoFailoPavadinimas = "studentas_operator_output_test.txt";
    {
        std::ofstream bandomasisFailas(bandomojoFailoPavadinimas);
        if (!patikrinti(static_cast<bool>(bandomasisFailas << pirmasIrasas << '\n'),
                        "operator<< raso i faila"))
            return 5;
    }
    std::ifstream bandomasisIrasas(bandomojoFailoPavadinimas);
    Studentas isFailo;
    if (!patikrinti(static_cast<bool>(bandomasisIrasas >> isFailo) &&
                    isFailo.getNd() == pirmasIrasas.getNd(),
                    "operator>> perskaito operator<< irasyta faila"))
        return 6;

    std::istringstream netaisyklingasIrasas("Neuzbaigtas irasas\n");
    Studentas issaugomas = pirmasIrasas;
    if (!patikrinti(!(netaisyklingasIrasas >> issaugomas) &&
                    issaugomas.getVardas() == pirmasIrasas.getVardas() &&
                    issaugomas.getNd() == pirmasIrasas.getNd(),
                    "netaisyklingas operator>> irasas nepakeicia objekto"))
        return 7;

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
    nuskaitytas.pridetiNdPazymi(4);
    if (!patikrinti(nukopijuotas.getNd() == std::vector<int>({8, 9}),
                    "kopijavimo konstruktorius nukopijuoja ND nepriklausomai"))
        return 8;

    Studentas priskirtas;
    priskirtas = nukopijuotas;
    if (!patikrinti(priskirtas.getNd() == nukopijuotas.getNd(),
                    "kopijavimo priskyrimas perkelia visas reikmes"))
        return 9;
    priskirtas = priskirtas;
    if (!patikrinti(priskirtas.getVardas() == "Ada" && priskirtas.getEgzaminas() == 10,
                    "kopijavimo priskyrimas saugiai veikia save priskyrus"))
        return 10;

    Studentas perkeltas = std::move(nukopijuotas);
    Studentas perkeltuPriskyrimu;
    perkeltuPriskyrimu = std::move(priskirtas);

    std::vector<Studentas> vektorius;
    vektorius.push_back(nuskaitytas);
    vektorius.push_back(std::move(perkeltas));
    if (!patikrinti(vektorius.size() == 2 && vektorius[1].getEgzaminas() == 10,
                    "kopijavimas ir perkelimas vector konteineryje"))
        return 11;

    std::list<Studentas> sarasas;
    sarasas.push_back(nuskaitytas);
    sarasas.push_back(std::move(perkeltuPriskyrimu));
    if (!patikrinti(sarasas.size() == 2 && sarasas.back().getNd().size() == 2,
                    "kopijavimas ir perkelimas list konteineryje"))
        return 12;

    std::cout << "Visi Studentas testai sekmingi.\n";
    return 0;
}
