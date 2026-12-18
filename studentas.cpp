#include "studentas.h"
#include <random>
#include <sstream>

// Atsitiktinių pažymių generavimas
void Studentas::generuotiPazymius(int kiekis) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 10);

    for (int i = 0; i < kiekis; i++) {
        nd_.push_back(dist(gen));
    }

    egzaminas_ = dist(gen);
}

void Studentas::spausdinti(std::ostream& os) const {
    os << vardas() << ' ' << pavarde();

    for (int pazymys : pazymiai()) {
        os << ' ' << pazymys;
    }

    os << ' ' << egzaminas();
}

// Studento duomenų skaitymas iš srauto
std::istream& Studentas::readStudent(std::istream& is) {
    return is >> *this;
}

std::istream& operator>>(std::istream& is, Studentas& studentas) {
    std::string eilute;
    if (!std::getline(is >> std::ws, eilute)) {
        return is;
    }

    std::istringstream eilutesSrautas(eilute);
    std::string vardas;
    std::string pavarde;

    if (!(eilutesSrautas >> vardas >> pavarde)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    int pazymys;
    std::vector<int> pazymiai;

    while (eilutesSrautas >> pazymys) {
        pazymiai.push_back(pazymys);
    }

    if (!eilutesSrautas.eof() || pazymiai.empty()) {
        is.setstate(std::ios::failbit);
        return is;
    }

    int egzaminas = pazymiai.back();
    pazymiai.pop_back();

    studentas.setVardas(vardas);
    studentas.setPavarde(pavarde);
    studentas.setPazymiai(pazymiai);
    studentas.setEgzaminas(egzaminas);

    return is;
}

std::ostream& operator<<(std::ostream& os, const Studentas& studentas) {
    studentas.spausdinti(os);
    return os;
}
