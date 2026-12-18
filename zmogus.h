/**
 * @file zmogus.h
 * @brief Abstrakčios žmogaus bazinės klasės aprašas.
 */

#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <ostream>
#include <string>

/**
 * @brief Bendra žmogaus informacija.
 *
 * Klasė abstrakti, nes išvestinė klasė turi aprašyti spausdinimą.
 */
class Zmogus {
protected:
    std::string vardas_;
    std::string pavarde_;

public:
    Zmogus() = default;
    Zmogus(const std::string& vardas, const std::string& pavarde);
    Zmogus(const Zmogus&) = default;
    Zmogus(Zmogus&&) noexcept = default;
    Zmogus& operator=(const Zmogus&) = default;
    Zmogus& operator=(Zmogus&&) noexcept = default;
    virtual ~Zmogus() = default;

    const std::string& vardas() const { return vardas_; }
    const std::string& pavarde() const { return pavarde_; }

    void setVardas(const std::string& vardas) { vardas_ = vardas; }
    void setPavarde(const std::string& pavarde) { pavarde_ = pavarde; }

    /** Išveda objekto informaciją į nurodytą srautą. */
    virtual void spausdinti(std::ostream& os) const = 0;
};

#endif
