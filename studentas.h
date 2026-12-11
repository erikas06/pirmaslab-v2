#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <iosfwd>
#include "zmogus.h"

class Studentas : public Žmogus {
private:
    std::vector<int> nd_;
    int egzaminas_;
    bool turiEgzamina_;

public:
    Studentas();
    explicit Studentas(std::istream& srautas);
    ~Studentas() override;

    Studentas(const Studentas& kitas);
    Studentas(Studentas&&) noexcept = default;
    Studentas& operator=(const Studentas& kitas);
    Studentas& operator=(Studentas&&) noexcept = default;

    friend std::istream& operator>>(std::istream& srautas, Studentas& studentas);
    friend std::ostream& operator<<(std::ostream& srautas, const Studentas& studentas);

    void isvesti(std::ostream& srautas) const override;

    const std::vector<int>& getNd() const;
    int getEgzaminas() const;
    bool turiEgzaminoPazymi() const;

    void pridetiNdPazymi(int pazymys);
    void setNd(std::vector<int> nd);
    void setEgzaminas(int egzaminas);
    void generuotiPazymius(int kiekis);

private:
    void sukeistiDuomenis(Studentas& kitas) noexcept;
};

#endif
