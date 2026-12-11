#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <iosfwd>
#include <string>
#include <utility>

class Žmogus {
public:
    Žmogus() = default;
    Žmogus(std::string vardas, std::string pavarde);
    Žmogus(const Žmogus&) = default;
    Žmogus(Žmogus&&) noexcept = default;
    Žmogus& operator=(const Žmogus&) = default;
    Žmogus& operator=(Žmogus&&) noexcept = default;
    virtual ~Žmogus();

    const std::string& getVardas() const noexcept;
    const std::string& getPavarde() const noexcept;
    void setVardas(std::string vardas);
    void setPavarde(std::string pavarde);
    virtual void isvesti(std::ostream& srautas) const = 0;

protected:
    void sukeistiBendrusDuomenis(Žmogus& kitas) noexcept;

private:
    std::string vardas_;
    std::string pavarde_;
};

std::ostream& operator<<(std::ostream& srautas, const Žmogus& zmogus);

#endif
