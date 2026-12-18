#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <iostream>
#include <utility>

#ifdef STUDENTAS_AS_STRUCT
struct Studentas {
#else
class Studentas {
#endif
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> nd_;
    int egzaminas_;

public:
    // Konstruktoriai
    Studentas() : egzaminas_(0) {}

    Studentas(std::istream& is) : egzaminas_(0) {
        readStudent(is);
    }

    Studentas(const std::string& v, const std::string& p,
              const std::vector<int>& paz, int e)
        : vardas_(v), pavarde_(p), nd_(paz), egzaminas_(e) {}

    // Kopijavimo konstruktorius
    Studentas(const Studentas& kitas)
        : vardas_(kitas.vardas_),
          pavarde_(kitas.pavarde_),
          nd_(kitas.nd_),
          egzaminas_(kitas.egzaminas_) {}

    // Perkėlimo konstruktorius
    Studentas(Studentas&& kitas) noexcept
        : vardas_(std::move(kitas.vardas_)),
          pavarde_(std::move(kitas.pavarde_)),
          nd_(std::move(kitas.nd_)),
          egzaminas_(kitas.egzaminas_) {
        kitas.egzaminas_ = 0;
    }

    // Kopijavimo priskyrimo operatorius
    Studentas& operator=(const Studentas& kitas) {
        if (this != &kitas) {
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
            nd_ = kitas.nd_;
            egzaminas_ = kitas.egzaminas_;
        }
        return *this;
    }

    // Perkėlimo priskyrimo operatorius
    Studentas& operator=(Studentas&& kitas) noexcept {
        if (this != &kitas) {
            vardas_ = std::move(kitas.vardas_);
            pavarde_ = std::move(kitas.pavarde_);
            nd_ = std::move(kitas.nd_);
            egzaminas_ = kitas.egzaminas_;

            kitas.egzaminas_ = 0;
        }
        return *this;
    }

    // Destruktorius
    ~Studentas() = default;

    // Getteriai
    inline std::string vardas() const { return vardas_; }
    inline std::string pavarde() const { return pavarde_; }
    inline const std::vector<int>& pazymiai() const { return nd_; }
    inline int egzaminas() const { return egzaminas_; }

    // Setteriai
    void setVardas(const std::string& v) { vardas_ = v; }
    void setPavarde(const std::string& p) { pavarde_ = p; }
    void setPazymiai(const std::vector<int>& paz) { nd_ = paz; }
    void setEgzaminas(int e) { egzaminas_ = e; }

    // Pažymių generavimas
    void generuotiPazymius(int kiekis);

    // Studento duomenų skaitymas
    std::istream& readStudent(std::istream& is);

    friend std::istream& operator>>(std::istream& is, Studentas& studentas);
    friend std::ostream& operator<<(std::ostream& os, const Studentas& studentas);
};

#endif
