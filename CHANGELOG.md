# Pakeitimų istorija

## v1.1 — 2026-12-11

- `Studentas` pakeistas iš `struct` į klasę su privačiais duomenų laukais.
- Pridėti numatytasis ir srauto konstruktoriai, destruktorius, `const` getteriai, duomenų nustatymo metodai bei aiškiai numatytos kopijavimo ir perkėlimo operacijos.
- Pažymių generavimas prieš naują generavimą išvalo ankstesnius pažymius.
- Pridėti automatiniai testai srauto konstruktoriui, pažymių generavimui ir darbui su `std::vector` bei `std::list`.
- Pridėtas deterministinis v1.0 `struct` ir v1.1 `class` palyginimas optimizavimo lygiais O1, O2 ir O3, naudojant 100 000 ir 1 000 000 studentų.
- Benchmarkų metodika, medianos ir neapdoroti CSV rezultatai pateikti README bei `docs/` kataloge.
