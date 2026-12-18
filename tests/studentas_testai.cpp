#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../studentas.h"

#include <sstream>
#include <type_traits>

static_assert(std::is_abstract<Zmogus>::value,
              "Zmogus turi likti abstrakti klase.");
static_assert(!std::is_abstract<Studentas>::value,
              "Studentas turi realizuoti abstrakcius metodus.");

TEST_CASE("Studentas kopijuojamas konstruktoriaus ir priskyrimo budu") {
    Studentas pradinis("Jonas", "Jonaitis", {8, 9, 10}, 7);

    Studentas kopija(pradinis);
    CHECK(kopija.vardas() == "Jonas");
    CHECK(kopija.pavarde() == "Jonaitis");
    CHECK((kopija.pazymiai() == std::vector<int>{8, 9, 10}));
    CHECK(kopija.egzaminas() == 7);

    Studentas priskirtas;
    priskirtas = pradinis;
    CHECK(priskirtas.vardas() == "Jonas");
    CHECK((priskirtas.pazymiai() == std::vector<int>{8, 9, 10}));
    CHECK(priskirtas.egzaminas() == 7);
}

TEST_CASE("Studento srauto operatoriai palaiko tekstine eilute") {
    std::istringstream ivedimoSrautas("Ona Onaityte 7 8 9 10");
    Studentas studentas;

    ivedimoSrautas >> studentas;

    CHECK((ivedimoSrautas.good() || ivedimoSrautas.eof()));
    CHECK(studentas.vardas() == "Ona");
    CHECK(studentas.pavarde() == "Onaityte");
    CHECK((studentas.pazymiai() == std::vector<int>{7, 8, 9}));
    CHECK(studentas.egzaminas() == 10);

    std::ostringstream isvedimoSrautas;
    isvedimoSrautas << studentas;
    CHECK(isvedimoSrautas.str() == "Ona Onaityte 7 8 9 10");
}

TEST_CASE("Studentas spausdinamas per Zmogus nuoroda") {
    Studentas studentas("Ieva", "Ievaitė", {10}, 9);
    const Zmogus& zmogus = studentas;
    std::ostringstream srautas;

    zmogus.spausdinti(srautas);

    CHECK(srautas.str() == "Ieva Ievaitė 10 9");
}

TEST_CASE("Netaisyklinga studento eilute nustato srauto klaida") {
    std::istringstream ivedimoSrautas("Petras Petraitis 8 klaida");
    Studentas studentas("Senas", "Irasas", {5}, 6);

    ivedimoSrautas >> studentas;

    CHECK(ivedimoSrautas.fail());
    CHECK(studentas.vardas() == "Senas");
    CHECK((studentas.pazymiai() == std::vector<int>{5}));
    CHECK(studentas.egzaminas() == 6);
}
