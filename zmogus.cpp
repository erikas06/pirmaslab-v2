#include "zmogus.h"

#include <ostream>

Žmogus::Žmogus(std::string vardas, std::string pavarde)
    : vardas_(std::move(vardas)), pavarde_(std::move(pavarde)) {}

Žmogus::~Žmogus() = default;

const std::string& Žmogus::getVardas() const noexcept { return vardas_; }
const std::string& Žmogus::getPavarde() const noexcept { return pavarde_; }
void Žmogus::setVardas(std::string vardas) { vardas_ = std::move(vardas); }
void Žmogus::setPavarde(std::string pavarde) { pavarde_ = std::move(pavarde); }

void Žmogus::sukeistiBendrusDuomenis(Žmogus& kitas) noexcept {
    vardas_.swap(kitas.vardas_);
    pavarde_.swap(kitas.pavarde_);
}

std::ostream& operator<<(std::ostream& srautas, const Žmogus& zmogus) {
    zmogus.isvesti(srautas);
    return srautas;
}
