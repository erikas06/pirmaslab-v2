/**
 * @file studentas.h
 * @brief Studento pažymių klasės aprašas.
 */

#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <iostream>
#include <utility>
#include "zmogus.h"

/**
 * @brief Studentas išsaugo namų darbų ir egzamino pažymius.
 *
 * Klasė paveldima iš Zmogus ir palaiko kopijavimą bei srauto operatorius.
 */
#ifdef STUDENTAS_AS_STRUCT
struct Studentas : public Zmogus {
#else
class Studentas : public Zmogus {
#endif
private:
    std::vector<int> nd_;
    int egzaminas_;

public:
    // Konstruktoriai
    /** Sukuria tuščią studentą su nuliniu egzamino pažymiu. */
    Studentas() : Zmogus(), egzaminas_(0) {}

    Studentas(std::istream& is) : egzaminas_(0) {
        readStudent(is);
    }

    /** Sukuria studentą iš vardo, pavardės, namų darbų ir egzamino pažymių. */
    Studentas(const std::string& v, const std::string& p,
              const std::vector<int>& paz, int e)
        : Zmogus(v, p), nd_(paz), egzaminas_(e) {}

    // Kopijavimo konstruktorius
    Studentas(const Studentas& kitas)
        : Zmogus(kitas),
          nd_(kitas.nd_),
          egzaminas_(kitas.egzaminas_) {}

    // Perkėlimo konstruktorius
    Studentas(Studentas&& kitas) noexcept
        : Zmogus(std::move(kitas)),
          nd_(std::move(kitas.nd_)),
          egzaminas_(kitas.egzaminas_) {
        kitas.egzaminas_ = 0;
    }

    // Kopijavimo priskyrimo operatorius
    Studentas& operator=(const Studentas& kitas) {
        if (this != &kitas) {
            Zmogus::operator=(kitas);
            nd_ = kitas.nd_;
            egzaminas_ = kitas.egzaminas_;
        }
        return *this;
    }

    // Perkėlimo priskyrimo operatorius
    Studentas& operator=(Studentas&& kitas) noexcept {
        if (this != &kitas) {
            Zmogus::operator=(std::move(kitas));
            nd_ = std::move(kitas.nd_);
            egzaminas_ = kitas.egzaminas_;

            kitas.egzaminas_ = 0;
        }
        return *this;
    }

    // Destruktorius
    ~Studentas() = default;

    // Getteriai
    inline const std::vector<int>& pazymiai() const { return nd_; }
    inline int egzaminas() const { return egzaminas_; }

    // Setteriai
    void setPazymiai(const std::vector<int>& paz) { nd_ = paz; }
    void setEgzaminas(int e) { egzaminas_ = e; }

    void spausdinti(std::ostream& os) const override;

    // Pažymių generavimas
    void generuotiPazymius(int kiekis);

    // Studento duomenų skaitymas
    std::istream& readStudent(std::istream& is);

    friend std::istream& operator>>(std::istream& is, Studentas& studentas);
    friend std::ostream& operator<<(std::ostream& os, const Studentas& studentas);
};

#endif
