#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <istream>

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> nd_;
    int egzaminas_;
    bool turiEgzamina_;

public:
    Studentas();
    explicit Studentas(std::istream& srautas);
    ~Studentas();

    Studentas(const Studentas&) = default;
    Studentas(Studentas&&) noexcept = default;
    Studentas& operator=(const Studentas&) = default;
    Studentas& operator=(Studentas&&) noexcept = default;

    const std::string& getVardas() const;
    const std::string& getPavarde() const;
    const std::vector<int>& getNd() const;
    int getEgzaminas() const;
    bool turiEgzaminoPazymi() const;

    void setVardas(const std::string& vardas);
    void setPavarde(const std::string& pavarde);
    void pridetiNdPazymi(int pazymys);
    void setNd(std::vector<int> nd);
    void setEgzaminas(int egzaminas);
    void generuotiPazymius(int kiekis);
};

#endif
