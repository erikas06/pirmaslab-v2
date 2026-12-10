#include "studentas.h"
#include <random>
#include <utility>

Studentas::Studentas()
    : vardas_(),
      pavarde_(),
      nd_(),
      egzaminas_(0),
      turiEgzamina_(false) {}

Studentas::Studentas(std::istream& srautas)
    : vardas_(),
      pavarde_(),
      nd_(),
      egzaminas_(0),
      turiEgzamina_(false) {
    srautas >> vardas_ >> pavarde_;

    int pazymys;
    while (srautas >> pazymys)
        nd_.push_back(pazymys);

    if (!nd_.empty()) {
        egzaminas_ = nd_.back();
        nd_.pop_back();
        turiEgzamina_ = true;
    }
}

Studentas::~Studentas() = default;

const std::string& Studentas::getVardas() const { return vardas_; }
const std::string& Studentas::getPavarde() const { return pavarde_; }
const std::vector<int>& Studentas::getNd() const { return nd_; }
int Studentas::getEgzaminas() const { return egzaminas_; }
bool Studentas::turiEgzaminoPazymi() const { return turiEgzamina_; }

void Studentas::setVardas(const std::string& vardas) { vardas_ = vardas; }
void Studentas::setPavarde(const std::string& pavarde) { pavarde_ = pavarde; }
void Studentas::pridetiNdPazymi(int pazymys) { nd_.push_back(pazymys); }
void Studentas::setNd(std::vector<int> nd) { nd_ = std::move(nd); }
void Studentas::setEgzaminas(int egzaminas) {
    egzaminas_ = egzaminas;
    turiEgzamina_ = true;
}

void Studentas::generuotiPazymius(int kiekis) {
    nd_.clear();
    egzaminas_ = 0;
    turiEgzamina_ = false;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 10);

    for (int i = 0; i < kiekis; i++) {
        nd_.push_back(dist(gen));
    }

    setEgzaminas(dist(gen));
}
