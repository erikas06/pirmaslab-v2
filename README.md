# Studentų rezultatų apdorojimo programa – v1.2t

## Projekto aprašymas

Programa skirta studentų namų darbų ir egzamino rezultatams įvesti arba nuskaityti, galutiniam balui apskaičiuoti, studentams suskirstyti į grupes ir rezultatams surikiuoti.

v1.2t versijoje tęsiama v1.1 klasės realizacija. Studentas turi Rule of Three metodus: kopijavimo konstruktorių, kopijavimo priskyrimo operatorių ir destruktorių. Taip pat perkrauti >> ir << srauto operatoriai, kad studento duomenis būtų galima nuskaityti ir išvesti C++ srautais.

## Projekto failai

- main.cpp – programos meniu, duomenų įvedimas ir galutinio balo skaičiavimas.
- studentas.h ir studentas.cpp – Studentas klasė, jos konstruktoriai, kopijavimo ir perkėlimo operacijos, getteriai bei setteriai.
- failai.h ir failai.cpp – failų skaitymas, generavimas, studentų skirstymas ir našumo bandymai.
- CMakeLists.txt – projekto konfigūravimas ir struct/class kompiliavimo parinktis.

## Pagrindiniai v1.2 pakeitimai

- struct Studentas pakeistas į class Studentas.
- Duomenų nariai yra private dalyje.
- Įgyvendinti numatytasis, std::istream, reikšmių, kopijavimo ir perkėlimo konstruktoriai.
- Įgyvendinti kopijavimo ir perkėlimo priskyrimo operatoriai bei destruktorius.
- Pridėti getteriai ir setteriai.
- Pridėtas kompiliavimo pasirinkimas, leidžiantis tą pačią Studentas realizaciją kompiliuoti kaip struct arba class.
- Pridėti operator>> ir operator<<; failo skaitymas ir ekrano išvestis naudoja šiuos operatorius.
- Meniu punktas 5 parodo kopijavimo konstruktorių, kopijavimo priskyrimą, nuskaitymą iš srauto bei įrašymą į ekraną ir failą.

## Kopijavimo ir srauto metodai

| Metodas | Paskirtis | Kaip parodomas programoje |
|---|---|---|
| Kopijavimo konstruktorius | Sukuria naują studentą, nukopijuodamas kito objekto duomenis. | Meniu 5: `Studentas kopija(pradinis)`. |
| Kopijavimo priskyrimas | Nukopijuoja kito objekto duomenis jau sukurtam objektui. | Meniu 5: `priskirtas = pradinis`. |
| Destruktorius | Objekto veikimo srities pabaigoje užbaigia jo gyvavimo laiką; `string` ir `vector` atmintį atlaisvina patys. | Meniu 5 objektai sunaikinami automatiškai, kai baigiasi veiksmo blokas. |
| `operator>>` | Skaito eilutę `vardas pavardė pažymiai... egzaminas`; paskutinis skaičius yra egzamino pažymys. | Naudojamas skaitant studentų failą ir meniu 5 `istringstream` pavyzdyje. |
| `operator<<` | Įrašo studentą ta pačia tarpais atskirta eilutės forma. | Naudojamas ekrane rodomam studentui ir demonstraciniam failui. |

Operatoriai naudojami ir įprastame programos darbe: `operator>>` skaito studentus iš failo, o `operator<<` rodo rankiniu būdu įvestą studentą ekrane. Formatas išsaugo esamą tekstinių studentų failų struktūrą.

### Duomenų įvestis ir išvestis

| Veiksmas | Kur duomenys ateina / keliauja | Programos vieta |
|---|---|---|
| Rankinė įvestis | Vartotojas suveda vardą, pavardę, namų darbų pažymius ir egzaminą klaviatūra. | `main.cpp`, pagrindinio darbo režimo meniu. |
| Automatinė įvestis | Programa sugeneruoja pažymius arba studentų duomenų failą. | `generuotiPazymius` ir failo generavimo meniu punktas. |
| Įvestis iš failo | Studentų eilutės nuskaitomos per `operator>>`. | `failai.cpp`, studentų failo skaitymo funkcija. |
| Išvestis į ekraną | Studentas rodomas per `operator<<`; rezultatai pateikiami meniu. | `main.cpp`. |
| Išvestis į failą | Grupavimo rezultatai įrašomi į rezultatų failus; meniu 5 įrašo operatoriaus pavyzdį. | `failai.cpp` ir `main.cpp`. |

Meniu punktas 5 leidžia pamatyti kopijavimo metodų ir srauto operatorių veikimą. Pagrindinis darbo procesas ir studentų skirstymo funkcijos išlieka tokie patys kaip v1.1.

## Reikalavimai

- C++17 palaikantis kompiliatorius (GCC, Clang arba MSVC).
- CMake 3.16 arba naujesnė versija.
- Ninja, jei naudojamos žemiau pateiktos Ninja komandos.

## Kompiliavimas ir paleidimas

Numatytoji konfigūracija kompiliuoja class variantą:

    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    .\build\programa.exe

Meniu galima pasirinkti:

1. Dirbti su std::vector.
2. Dirbti su std::list.
3. Paleisti automatinį našumo testą.

Pagrindiniame darbo režime galima įvesti studentus, skaityti juos iš failo, generuoti studentų failą ir suskirstyti studentus į grupes. Galutiniai rezultatai įrašomi rezultatų failuose.

### Struct ir class variantų kūrimas

Tas pats Studentas kodas kompiliuojamas abiem atvejais. Laukai lieka private, o vieši metodai public; taip lyginamas struct ir class raktažodžio numatytasis prieigos lygis, o ne dvi skirtingos realizacijos.

Struct versija:

    cmake -S . -B build-struct -G Ninja -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/c++.exe" -DSTUDENTAS_AS_STRUCT=ON -DCMAKE_BUILD_TYPE=Release
    cmake --build build-struct

Class versija:

    cmake -S . -B build-class -G Ninja -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/c++.exe" -DSTUDENTAS_AS_STRUCT=OFF -DCMAKE_BUILD_TYPE=Release
    cmake --build build-class

### O1, O2 ir O3 build'ai

Kiekvienam optimizavimo lygiui naudojamas atskiras build katalogas:

    cmake -S . -B build-O1 -G Ninja -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/c++.exe" -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O1 -DNDEBUG"
    cmake --build build-O1

    cmake -S . -B build-O2 -G Ninja -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/c++.exe" -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG"
    cmake --build build-O2

    cmake -S . -B build-O3 -G Ninja -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/c++.exe" -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O3 -DNDEBUG"
    cmake --build build-O3

Našumo testą paleiskite meniu pasirinkę 3. PowerShell galima perduoti pasirinkimą taip:

    "3" | .\build-O1\programa.exe

Kiekvieno testo sukurtą benchmark_strategijos.csv išsaugokite atitinkamai kaip benchmark_O1.csv, benchmark_O2.csv arba benchmark_O3.csv.

## Našumo testavimo metodika

Automatinis bandymas naudoja 100 000 ir 1 000 000 studentų rinkinius. Kiekvienas bandymas pakartojamas penkis kartus, naudojami tie patys deterministiškai sugeneruoti duomenys.

Lyginami std::vector ir std::list konteineriai bei trys studentų skirstymo strategijos. Tikrinamas grupių dydis ir studentų duomenų kontrolinės sumos. Matuojamas failo nuskaitymas, grupavimas ir rūšiavimas. Rezultatų failų įrašymas šiame bandyme sąmoningai neatliekamas, todėl CSV stulpelio irasymas_s reikšmė yra 0.000000 ir neturi būti interpretuojama kaip išmatuotas įrašymo laikas.

Struct/class palyginime visiems variantams naudotas tas pats konteineris – vector. Pagal matuotą grupavimo laiką 2 strategija buvo greičiausia šiame konteineryje abiem studentų dydžiams, todėl struct, class ir O1/O2/O3 palyginimai pateikiami su ta pačia strategija. Lentelėse nurodyti penkių pakartojimų vidurkiai.

## Struct ir class palyginimo rezultatai

Laikai sekundėmis, EXE dydis baitais. Abu variantai kompiliuoti Release režimu. Čia lyginama ta pati Studentas realizacija, kompiliuota struct arba class raktažodžiu.

| Variantas | Studentų skaičius | Konteineris | Nuskaitymas / grupavimas / rūšiavimas (s) | EXE dydis (baitais) |
|---|---:|---|---:|---:|
| struct | 100 000 | vector, strategija 2 | 0.349468 / 0.011645 / 0.097592 | 353605 |
| struct | 1 000 000 | vector, strategija 2 | 3.546144 / 0.116742 / 1.623699 | 353605 |
| class | 100 000 | vector, strategija 2 | 0.357677 / 0.011517 / 0.088818 | 353605 |
| class | 1 000 000 | vector, strategija 2 | 3.395811 / 0.101748 / 1.438941 | 353605 |

## O1, O2 ir O3 palyginimo rezultatai

Šio palyginimo programos kompiliuotos kaip class variantas. Laikai sekundėmis, EXE dydis baitais. Kiekviena eilutė rodo vector konteinerio ir 2 strategijos vidurkį konkrečiam studentų skaičiui.

| Optimizacija | Studentų skaičius | Konteineris ir strategija | Nuskaitymas / grupavimas / rūšiavimas (s) | EXE dydis (baitais) |
|---|---:|---|---:|---:|
| O1 | 100 000 | vector, strategija 2 | 0.350273 / 0.013576 / 0.097518 | 333309 |
| O1 | 1 000 000 | vector, strategija 2 | 4.590992 / 0.142116 / 2.022298 | 333309 |
| O2 | 100 000 | vector, strategija 2 | 0.346581 / 0.011193 / 0.097195 | 284389 |
| O2 | 1 000 000 | vector, strategija 2 | 3.780969 / 0.132709 / 1.883049 | 284389 |
| O3 | 100 000 | vector, strategija 2 | 0.360435 / 0.011446 / 0.095224 | 353605 |
| O3 | 1 000 000 | vector, strategija 2 | 3.685860 / 0.113370 / 1.585022 | 353605 |

## Rezultatų aptarimas

Struct ir class vykdomųjų failų dydis šiuose bandymuose vienodas. Class variantas 1 000 000 studentų bandyme turėjo trumpesnį nuskaitymo, grupavimo ir rūšiavimo laiką, tačiau šie matavimai viename kompiuteryje neįrodo, kad class raktažodis savaime yra greitesnis. Abiejų variantų kodas ir duomenys vienodi, o laikus gali paveikti sistemos apkrova bei failų skaitymo sąlygos.

O2 sukūrė mažiausią vykdomąjį failą. 1 000 000 studentų bandyme O3 buvo greičiausias grupuojant ir rūšiuojant, o O1 turėjo ilgesnius laikus. Nuskaitymo rezultatai svyravo, todėl optimizavimo lygius reikia vertinti pagal atskirą operaciją ir duomenų dydį.

## Testavimo aplinka

- Procesorius: Intel Core i5-6440HQ, 2.60 GHz.
- Branduoliai: 4; loginiai procesoriai: 4.
- Operatyvioji atmintis: 8 GB DDR4, 2133 MHz.
- Diskas: SK hynix SC300 M.2, 256 GB SSD.
- Kompiliatorius: GCC 16.1.0.
- C++ standartas: C++17.
- Build sistema: CMake ir Ninja.

## Rezultatų failai

- benchmark_struct.csv – struct varianto bandymų eilutės ir vidurkiai.
- benchmark_class.csv – class varianto bandymų eilutės ir vidurkiai.
- palyginimas_struct_class_dydziai.csv – struct ir class vykdomųjų failų dydžiai.
- benchmark_O1.csv, benchmark_O2.csv ir benchmark_O3.csv – optimizavimo bandymų rezultatai.
- palyginimas_O1_O2_O3_dydziai.csv – O1, O2 ir O3 vykdomųjų failų dydžiai.

Kiekviename benchmark CSV pateikti penki atskiri bandymai ir atskiros vidurkio eilutės. Išsamų rezultatų palyginimą galima atkurti iš šių CSV failų.

## Našumo rezultatų diagrama

Toliau pateiktas grupavimo laikų grafikas yra ankstesnio našumo bandymo vizualizacija. Skaičių lentelės ir CSV failai aukščiau nurodo v1.1t matavimus; grafikas yra vaizdinė ankstesnio projekto analizės medžiaga.

![Studentų grupavimo laikai skirtingiems konteineriams ir strategijoms](docs/grouping.png)
