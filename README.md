# Studentų rezultatų apdorojimo programa – v1.1

## Projekto aprašymas

Programa skirta studentų namų darbų ir egzamino rezultatams įvesti arba nuskaityti, galutiniam balui apskaičiuoti, studentams suskirstyti į grupes ir rezultatams surikiuoti.

v1.1 versijoje Studentas realizuotas kaip klasė su privačiais duomenimis. Programoje galima rinktis std::vector arba std::list ir išbandyti tris studentų skirstymo strategijas.

## Projekto failai

- main.cpp – programos meniu, duomenų įvedimas ir galutinio balo skaičiavimas.
- studentas.h ir studentas.cpp – Studentas klasė, jos konstruktoriai, kopijavimo ir perkėlimo operacijos, getteriai bei setteriai.
- failai.h ir failai.cpp – failų skaitymas, generavimas, studentų skirstymas ir našumo bandymai.
- CMakeLists.txt – projekto konfigūravimas ir struct/class kompiliavimo parinktis.

## Pagrindiniai v1.1 pakeitimai

- struct Studentas pakeistas į class Studentas.
- Duomenų nariai yra private dalyje.
- Įgyvendinti numatytasis, std::istream, reikšmių, kopijavimo ir perkėlimo konstruktoriai.
- Įgyvendinti kopijavimo ir perkėlimo priskyrimo operatoriai bei destruktorius.
- Pridėti getteriai ir setteriai.
- Pridėtas kompiliavimo pasirinkimas, leidžiantis tą pačią Studentas realizaciją kompiliuoti kaip struct arba class.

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

Struct/class ir O1/O2/O3 lentelėse žemiau pateikti tik 3 strategijos penkių pakartojimų vidurkiai. Konteineriai ir studentų kiekiai pateikiami atskirai, jų rezultatai nesuplakti.

## Struct ir class palyginimo rezultatai

Laikai sekundėmis, EXE dydis baitais. Abu variantai kompiliuoti Release režimu. Čia lyginama ta pati Studentas realizacija, kompiliuota struct arba class raktažodžiu.

| Variantas | Studentų skaičius | Konteineris | Nuskaitymas / grupavimas / rūšiavimas (s) | EXE dydis (baitais) |
|---|---:|---|---:|---:|
| struct | 100 000 | vector | 0.366293 / 0.014720 / 0.099393 | 353605 |
| struct | 100 000 | list | 0.350239 / 0.005844 / 0.085623 | 353605 |
| struct | 1 000 000 | vector | 3.604776 / 0.151879 / 1.544439 | 353605 |
| struct | 1 000 000 | list | 3.792124 / 0.064560 / 1.484616 | 353605 |
| class | 100 000 | vector | 0.359786 / 0.012871 / 0.095803 | 353605 |
| class | 100 000 | list | 0.358960 / 0.006038 / 0.082627 | 353605 |
| class | 1 000 000 | vector | 3.403962 / 0.134309 / 1.471509 | 353605 |
| class | 1 000 000 | list | 3.419205 / 0.061352 / 1.277124 | 353605 |

## O1, O2 ir O3 palyginimo rezultatai

Šio palyginimo programos kompiliuotos kaip class variantas. Laikai sekundėmis, EXE dydis baitais. Kiekviena eilutė rodo 3 strategijos vidurkį konkrečiam konteineriui ir studentų skaičiui.

| Optimizacija | Studentų skaičius | Konteineris | Nuskaitymas / grupavimas / rūšiavimas (s) | EXE dydis (baitais) |
|---|---:|---|---:|---:|
| O1 | 100 000 | vector | 0.355836 / 0.014580 / 0.112130 | 333309 |
| O1 | 100 000 | list | 0.354782 / 0.006601 / 0.102068 | 333309 |
| O1 | 1 000 000 | vector | 3.503062 / 0.162146 / 1.678651 | 333309 |
| O1 | 1 000 000 | list | 3.824095 / 0.072749 / 2.006950 | 333309 |
| O2 | 100 000 | vector | 0.346841 / 0.012804 / 0.101225 | 284389 |
| O2 | 100 000 | list | 0.344790 / 0.006578 / 0.091058 | 284389 |
| O2 | 1 000 000 | vector | 3.689979 / 0.182688 / 1.705612 | 284389 |
| O2 | 1 000 000 | list | 3.684875 / 0.079940 / 1.759033 | 284389 |
| O3 | 100 000 | vector | 0.343173 / 0.013716 / 0.089841 | 353605 |
| O3 | 100 000 | list | 0.367678 / 0.006750 / 0.087393 | 353605 |
| O3 | 1 000 000 | vector | 3.532130 / 0.154942 / 1.525854 | 353605 |
| O3 | 1 000 000 | list | 3.581536 / 0.068274 / 1.392500 | 353605 |

## Rezultatų aptarimas

Struct ir class vykdomųjų failų dydis šiuose bandymuose vienodas. Laikų skirtumai yra nedideli ir nėra pakankami teigti, kad vienas raktažodis savaime yra greitesnis; abiejų variantų laikas priklauso ir nuo sistemos apkrovos bei failų skaitymo sąlygų.

O2 sukūrė mažiausią vykdomąjį failą. O3 kai kuriose rūšiavimo eilutėse buvo greitesnis, tačiau O1, O2 ir O3 rezultatai neparodo vieno optimizavimo lygio, kuris būtų greičiausias visoms operacijoms, abiem konteineriams ir abiem duomenų dydžiams. Todėl lenteles reikia vertinti pagal atskirą operaciją, konteinerį ir studentų skaičių.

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
