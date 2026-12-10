#include "studentas.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#ifndef STUDENTAS_BENCH_OPT_LEVEL
#define STUDENTAS_BENCH_OPT_LEVEL 0
#endif

namespace {
using Laikrodis = std::chrono::steady_clock;
constexpr int ND_KIEKIS = 15;
constexpr int KARTOJIMU_SK = 5;
constexpr std::size_t STUDENTU_KIEKIAI[] = {100000, 1000000};

struct StudentasV10 {
    std::string vardas;
    std::string pavarde;
    std::vector<int> nd;
    int egzaminas = 0;
};

struct Matavimas {
    double kurimas = 0.0;
    double skaiciavimas = 0.0;
    double kopijavimas = 0.0;
    double kontrolineSuma = 0.0;
    std::size_t silpnuStudentu = 0;
};

int ndPazymys(std::size_t studentoIndeksas, int ndIndeksas) {
    return static_cast<int>(
        (studentoIndeksas * 17 + static_cast<std::size_t>(ndIndeksas) * 13) % 10) + 1;
}

int egzaminoPazymys(std::size_t studentoIndeksas) {
    return static_cast<int>((studentoIndeksas * 19 + 3) % 10) + 1;
}

std::vector<StudentasV10> sukurtiV10Duomenis(std::size_t kiekis, double& sekundes) {
    const auto pradzia = Laikrodis::now();
    std::vector<StudentasV10> studentai;
    studentai.reserve(kiekis);

    for (std::size_t i = 0; i < kiekis; ++i) {
        studentai.emplace_back();
        StudentasV10& studentas = studentai.back();
        const std::string vardas = "Vardas" + std::to_string(i);
        const std::string pavarde = "Pavarde" + std::to_string(i);
        studentas.vardas = vardas;
        studentas.pavarde = pavarde;
        studentas.nd.reserve(ND_KIEKIS);
        for (int j = 0; j < ND_KIEKIS; ++j)
            studentas.nd.push_back(ndPazymys(i, j));
        studentas.egzaminas = egzaminoPazymys(i);
    }

    sekundes = std::chrono::duration<double>(Laikrodis::now() - pradzia).count();
    return studentai;
}

std::vector<Studentas> sukurtiV11Duomenis(std::size_t kiekis, double& sekundes) {
    const auto pradzia = Laikrodis::now();
    std::vector<Studentas> studentai;
    studentai.reserve(kiekis);

    for (std::size_t i = 0; i < kiekis; ++i) {
        studentai.emplace_back();
        Studentas& studentas = studentai.back();
        const std::string vardas = "Vardas" + std::to_string(i);
        const std::string pavarde = "Pavarde" + std::to_string(i);
        studentas.setVardas(vardas);
        studentas.setPavarde(pavarde);

        std::vector<int> nd;
        nd.reserve(ND_KIEKIS);
        for (int j = 0; j < ND_KIEKIS; ++j)
            nd.push_back(ndPazymys(i, j));
        studentas.setNd(std::move(nd));
        studentas.setEgzaminas(egzaminoPazymys(i));
    }

    sekundes = std::chrono::duration<double>(Laikrodis::now() - pradzia).count();
    return studentai;
}

Matavimas matuotiV10(std::size_t kiekis) {
    Matavimas matavimas;
    std::vector<StudentasV10> studentai =
        sukurtiV10Duomenis(kiekis, matavimas.kurimas);

    const auto skaiciavimoPradzia = Laikrodis::now();
    double suma = 0.0;
    for (const StudentasV10& studentas : studentai) {
        double ndSuma = 0.0;
        for (int pazymys : studentas.nd)
            ndSuma += pazymys;
        const double galutinis =
            0.4 * (ndSuma / studentas.nd.size()) + 0.6 * studentas.egzaminas;
        suma += galutinis;
        if (galutinis < 5.0)
            ++matavimas.silpnuStudentu;
    }
    matavimas.skaiciavimas =
        std::chrono::duration<double>(Laikrodis::now() - skaiciavimoPradzia).count();
    matavimas.kontrolineSuma = suma;

    const auto kopijavimoPradzia = Laikrodis::now();
    const std::vector<StudentasV10> kopija = studentai;
    matavimas.kopijavimas =
        std::chrono::duration<double>(Laikrodis::now() - kopijavimoPradzia).count();
    if (kopija.size() != studentai.size())
        std::abort();

    return matavimas;
}

Matavimas matuotiV11(std::size_t kiekis) {
    Matavimas matavimas;
    std::vector<Studentas> studentai =
        sukurtiV11Duomenis(kiekis, matavimas.kurimas);

    const auto skaiciavimoPradzia = Laikrodis::now();
    double suma = 0.0;
    for (const Studentas& studentas : studentai) {
        double ndSuma = 0.0;
        for (int pazymys : studentas.getNd())
            ndSuma += pazymys;
        const double galutinis =
            0.4 * (ndSuma / studentas.getNd().size()) +
            0.6 * studentas.getEgzaminas();
        suma += galutinis;
        if (galutinis < 5.0)
            ++matavimas.silpnuStudentu;
    }
    matavimas.skaiciavimas =
        std::chrono::duration<double>(Laikrodis::now() - skaiciavimoPradzia).count();
    matavimas.kontrolineSuma = suma;

    const auto kopijavimoPradzia = Laikrodis::now();
    const std::vector<Studentas> kopija = studentai;
    matavimas.kopijavimas =
        std::chrono::duration<double>(Laikrodis::now() - kopijavimoPradzia).count();
    if (kopija.size() != studentai.size())
        std::abort();

    return matavimas;
}

void rasytiEilute(
    std::ofstream& csv,
    const char* tipas,
    std::size_t kiekis,
    int kartojimas,
    const Matavimas& matavimas) {
    csv << STUDENTAS_BENCH_OPT_LEVEL << ','
        << tipas << ','
        << kiekis << ','
        << kartojimas << ','
        << std::fixed << std::setprecision(6)
        << matavimas.kurimas << ','
        << matavimas.skaiciavimas << ','
        << matavimas.kopijavimas << ','
        << matavimas.kontrolineSuma << ','
        << matavimas.silpnuStudentu << '\n';
}
} // namespace

int main(int argc, char* argv[]) {
    const std::string failoPavadinimas = argc > 1
        ? argv[1]
        : "studentas_benchmark_O" + std::to_string(STUDENTAS_BENCH_OPT_LEVEL) + ".csv";
    std::ofstream csv(failoPavadinimas);
    if (!csv) {
        std::cerr << "Nepavyko sukurti CSV failo: " << failoPavadinimas << '\n';
        return 1;
    }

    csv << "optimizavimas,tipas,studentu_kiekis,kartojimas,"
           "kurimas_s,skaiciavimas_s,kopijavimas_s,kontrolines_sumos,"
           "silpnu_studentu\n";

    std::cout << "Optimizavimo lygis O" << STUDENTAS_BENCH_OPT_LEVEL
              << "; matavimai: " << failoPavadinimas << '\n';

    for (std::size_t kiekis : STUDENTU_KIEKIAI) {
        for (int kartojimas = 1; kartojimas <= KARTOJIMU_SK; ++kartojimas) {
            Matavimas v10;
            Matavimas v11;
            if (kartojimas % 2 == 1) {
                v10 = matuotiV10(kiekis);
                v11 = matuotiV11(kiekis);
            } else {
                v11 = matuotiV11(kiekis);
                v10 = matuotiV10(kiekis);
            }

            if (v10.silpnuStudentu != v11.silpnuStudentu ||
                v10.kontrolineSuma != v11.kontrolineSuma) {
                std::cerr << "Struct ir class rezultatai nesutampa.\n";
                return 2;
            }

            rasytiEilute(csv, "struct_v10", kiekis, kartojimas, v10);
            rasytiEilute(csv, "class_v11", kiekis, kartojimas, v11);
            std::cout << kiekis << " studentu, kartojimas " << kartojimas
                      << ": rezultatai sutampa\n";
        }
    }

    return csv ? 0 : 3;
}
