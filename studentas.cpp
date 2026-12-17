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

// Studento duomenų skaitymas iš srauto
std::istream& Studentas::readStudent(std::istream& is) {
    std::string eilute;
    std::getline(is, eilute);

    std::istringstream eilutesSrautas(eilute);

    eilutesSrautas >> vardas_ >> pavarde_;

    nd_.clear();

    int pazymys;
    std::vector<int> visiPazymiai;

    while (eilutesSrautas >> pazymys) {
        visiPazymiai.push_back(pazymys);
    }

    if (!visiPazymiai.empty()) {
        egzaminas_ = visiPazymiai.back();
        visiPazymiai.pop_back();
        nd_ = visiPazymiai;
    }

    return is;
}