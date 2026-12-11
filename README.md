# Studentų rezultatų apdorojimo programa – v1.5

## Projekto aprašymas

Programa skirta studentų namų darbų ir egzamino rezultatams įvesti, saugoti, apskaičiuoti galutinį įvertinimą bei suskirstyti studentus į dvi grupes.

## v1.5 – abstrakti bazinė klasė „Žmogus“

`Studentas` dabar yra išvestinė klasė (`class Studentas : public Žmogus`). Bazinė `Žmogus` klasė saugo bendrus laukus `vardas_` ir `pavarde_`, o `Studentas` saugo ND ir egzamino pažymius. Abiejų klasių duomenų laukai yra `private`; išvestinė klasė bendrus duomenis pasiekia per `const` getterius ir setterius.

| Klasė / metodas | Paskirtis |
|---|---|
| `Žmogus` | Abstrakti bazinė klasė, turinti bendrus vardo ir pavardės laukus, getterius, setterius ir virtualų destruktorių. |
| `virtual void isvesti(std::ostream&) const = 0` | Grynas virtualus metodas. Dėl jo `Žmogus` yra abstrakti klasė ir negalima sukurti `Žmogus` objekto. |
| `Studentas : public Žmogus` | Konkreti išvestinė klasė, papildanti bazę pažymiais ir įgyvendinanti `isvesti`. |
| `operator<<(std::ostream&, const Žmogus&)` | Išveda išvestinės klasės duomenis per virtualų iškvietimą; tinka polimorfinei `Žmogus` nuorodai. |

Klasės ryšys:

```text
          Žmogus (abstrakti)
                  ▲
                  │ paveldi
              Studentas
```

Abstraktumas patikrinamas kompiliavimo metu testuose: `static_assert(std::is_abstract_v<Žmogus>)`. Tiesioginis kūrimas `Žmogus asmuo;` taip pat nesikompiliuotų, nes klasė neturi grynojo virtualaus metodo realizacijos. Testas perduoda `Studentas` kaip `const Žmogus&` ir patikrina, kad išvedamas tas pats v1.2 įrašo formatas.

Paveldėjimas nepakeičia v1.2 veikimo logikos: rankinis ir automatinis duomenų įvedimas, failų skaitymas, grupavimas, rikiavimas, rezultatų išvedimas bei `Studentas` srautų operatoriai išlieka. Failo įrašo formatas ir toliau yra `Vardas Pavarde ND... Egzaminas`.

`Studentas` išlaiko v1.2 Rule of Three: kopijavimo konstruktorius nukopijuoja ir bazinę dalį, ir pažymius; kopijavimo priskyrimas saugiai sukeičia bendrus bei studento duomenis; virtualus destruktorius apibrėžtas `.cpp` faile. Perkėlimo konstruktorius ir priskyrimas lieka numatytieji.

## v1.2 – Rule of Three ir įvesties / išvesties operatoriai

`Studentas` saugo `std::string` ir `std::vector<int>` narius, todėl šių narių atmintį valdo standartinės bibliotekos RAII tipai. Klasėje aiškiai realizuota Rule of Three sąsaja:

| Metodas | Realizacija | Paskirtis |
|---|---|---|
| Destruktorius | `~Studentas()` | Užbaigia objekto gyvavimo laiką; `string` ir `vector` destruktoriai atlaisvina savo resursus. |
| Kopijavimo konstruktorius | `Studentas(const Studentas&)` | Nukopijuoja vardą, pavardę, pažymių vektorių ir egzamino būseną. Vektorius kopijuojamas atskirai, todėl objektai nesidalija jo atmintimi. |
| Kopijavimo priskyrimas | `Studentas& operator=(const Studentas&)` | Naudoja copy-and-swap: pirma sukuria kopiją, tada sukeičia laukus. Tai saugu priskiriant objektą jam pačiam ir palieka seną objektą nepakeistą, jei kopijavimas nepavyksta. |

Papildomai palikti numatytieji perkėlimo konstruktorius ir priskyrimo operatorius, kad objektus būtų galima efektyviai perkelti tarp `std::vector` ir `std::list` konteinerių.

### Srautų operatoriai

| Operatorius | Elgsena | Naudojimas programoje |
|---|---|---|
| `std::istream& operator>>(std::istream&, Studentas&)` | Nuskaito vieną visą eilutę: vardas, pavardė, ND pažymiai, paskutinis skaičius – egzaminas. Netaisyklinga eilutė nustato `failbit` ir nekeičia ankstesnio objekto. | Naudojamas skaitant studentų duomenų failą. |
| `std::ostream& operator<<(std::ostream&, const Studentas&)` | Išveda tą patį vienos eilutės formatą; naujos eilutės simbolį prideda kviečiantysis. | Įvestas studentas parodomas ekrane; operatorius tinka ir `std::ofstream` failų srautams. |

Įrašo formatas suderinamas su esamais duomenų failais, kuriuose paskutinis pažymys yra egzaminas, o prieš jį esantys pažymiai – ND:

```text
Vardas Pavarde 8 9 10
```

Čia `8` ir `9` yra ND pažymiai, o `10` – egzamino pažymys. Failo antraštę prieš įrašų ciklą praleidžia failų skaitymo funkcija.

### Įvesties ir išvesties būdai

| Būdas | Kaip veikia v1.2 programoje |
|---|---|
| Rankinė įvestis | Meniu pasirinkus studentų įvedimą, programa paprašo vardo, pavardės, ND ir egzamino pažymio. Duomenys nustatomi per `setVardas`, `setPavarde`, `pridetiNdPazymi` ir `setEgzaminas`; pažymiai validuojami kaip ir ankstesnėje versijoje. |
| Automatinė įvestis | Rankinio įvedimo meniu galima pasirinkti atsitiktinių pažymių generavimą; `generuotiPazymius` sukuria ND ir egzamino pažymį. |
| Įvestis iš failo | Failo skaitytuvas kiekvieną duomenų eilutę perduoda `operator>>` operatoriui. Pirmoji failo antraštės eilutė praleidžiama. |
| Išvestis į ekraną | Po rankinio įvedimo įrašo eilutė parodoma naudojant `std::cout << studentas`. |
| Išvestis į failą | `operator<<` priima bendrą `std::ostream`, todėl tinka ir `std::ofstream`. Testas patikrina įrašymą į failą bei nuskaitymą atgal. Programos rezultatų failai ir toliau rašomi esamu lentelės formatu. |

Srautų operatorių pavyzdžiai:

```cpp
Studentas studentas;
std::cin >> studentas;                 // viena studento eilutė iš ekrano
std::cout << studentas << '\n';        // ta pati eilutė į ekraną

std::ofstream failas("studentas.txt");
failas << studentas << '\n';           // ta pati eilutė į failą
```

Automatiniai `studentas_tests` testai tikrina numatytąją objekto būseną, srauto konstruktorių, `>>` ir `<<`, įrašymą į failą, Rule of Three kopijavimą, savęs priskyrimą, pakartotinį pažymių generavimą bei kopijavimą ir perkėlimą per `vector` ir `list`.

## v1.1 pakeitimai

`Studentas` pakeistas iš `struct` į klasę. Vardas, pavardė, namų darbų pažymiai ir egzamino pažymys yra privatūs. Klasė turi numatytąjį ir duomenų srauto konstruktorius, destruktorių, `const` getterius bei duomenų nustatymo metodus. Kopijavimo ir perkėlimo operacijos išlaiko suderinamumą su `std::vector` ir `std::list`.

Pridėti automatiniai `Studentas` testai: jie tikrina srauto konstruktorių, pažymių generavimo pakartojimą bei kopijavimą ir perkėlimą abiejuose konteineriuose.

## `struct` ir `class` našumo palyginimas

Palygintas ankstesnės v1.0 duomenų struktūros atitikmuo (`struct_v10`) su v1.1 `Studentas` klase (`class_v11`). Abiem atvejais naudoti vienodi, deterministiškai sudaryti studentų duomenys: vardas, pavardė, 15 ND pažymių ir egzamino pažymys. Matavimai atlikti `std::vector` konteineryje, kad būtų lyginamos studentų reprezentacijos, o ne skirtingų konteinerių paskirstymo savybės.

Matuotos trys operacijos:

- **Kūrimas** – studentų objektų sudarymas ir užpildymas.
- **Skaičiavimas** – galutinio balo apskaičiavimas iš ND vidurkio ir egzamino pažymio, kartu suskaičiuojant silpnus studentus.
- **Kopijavimas** – viso studentų `vector` nukopijavimas.

Kiekvienas bandymas pakartotas penkis kartus. `struct` ir `class` eiliškumas kartojimuose kaitaliotas. Lentelėje pateiktos penkių matavimų medianos sekundėmis; visi atskiri matavimai išsaugoti CSV failuose. Kiekvienoje poroje gauta vienoda kontrolinė suma ir vienodas silpnų studentų skaičius.

| Optimizavimas | Studentų sk. | `struct` kūrimas | `class` kūrimas | `struct` skaičiavimas | `class` skaičiavimas | `struct` kopijavimas | `class` kopijavimas |
|---|---:|---:|---:|---:|---:|---:|---:|
| O1 | 100 000 | 0,026924 | 0,027981 | 0,003662 | 0,004210 | 0,014833 | 0,017038 |
| O1 | 1 000 000 | 0,297726 | 0,281382 | 0,032894 | 0,038343 | 0,153366 | 0,157190 |
| O2 | 100 000 | 0,023695 | 0,023656 | 0,003308 | 0,003762 | 0,013444 | 0,014235 |
| O2 | 1 000 000 | 0,252597 | 0,250516 | 0,033925 | 0,035392 | 0,157568 | 0,145448 |
| O3 | 100 000 | 0,023940 | 0,025454 | 0,003857 | 0,004096 | 0,015521 | 0,015196 |
| O3 | 1 000 000 | 0,240172 | 0,250228 | 0,030514 | 0,032053 | 0,140082 | 0,152458 |

Kūrimo ir kopijavimo laikai tarp reprezentacijų kinta nežymiai ir nevienodai, todėl pagal šį bandymą negalima teigti, kad viena visada greitesnė. Klasės skaičiavimo laikas šiame projekte šiek tiek didesnis: jos getteriai apibrėžti atskirame `.cpp` faile ir matuojant kompiliuoti be LTO, todėl kompiliatorius negali jų įterpti į skaičiavimo ciklą. Tai atspindi dabartinį projekto išdėstymą. Privačių laukų naudojimas savaime negarantuoja tokios kainos: metodų apibrėžimas antraštėje arba LTO gali pakeisti optimizavimo galimybes.

Bandymams naudotas GCC 16.1.0 (MSYS2), C++17 ir tiesiogiai pritaikytos `-O1`, `-O2` bei `-O3` vėliavėlės. Naudota projekto kompiuterio konfigūracija, aprašyta žemiau esančiame techninės įrangos skyriuje. Rezultatai priklauso nuo kompiliatoriaus, sistemos apkrovos ir aparatinės įrangos, todėl reikėtų juos laikyti šio bandymo matavimais, o ne universaliais klasės ir struktūros skirtumais.

Neapdoroti rezultatai: [O1 CSV](docs/studentas_comparison_O1.csv), [O2 CSV](docs/studentas_comparison_O2.csv), [O3 CSV](docs/studentas_comparison_O3.csv).

### Kompiliavimas ir bandymų paleidimas

```powershell
cmake -S . -B build-v12
cmake --build build-v12 --config Release
ctest --test-dir build-v12 -C Release --output-on-failure
```

Benchmarkų vykdomieji failai yra `studentas_benchmark_O1`, `studentas_benchmark_O2` ir `studentas_benchmark_O3`. Kiekvienas priima pasirenkamą CSV kelio argumentą; be jo sukuria atitinkamo optimizavimo lygio CSV dabartiniame kataloge.

Šioje versijoje įgyvendintos ir palygintos trys studentų skirstymo strategijos, naudojant `std::vector` ir `std::list` konteinerius. Atlikti našumo testai su penkiais skirtingais studentų duomenų kiekiais.

## Pagrindinės funkcijos

- Studentų duomenų įvedimas rankiniu būdu.
- Studentų duomenų nuskaitymas iš failo.
- Atsitiktinių studentų duomenų failų generavimas.
- Galutinio studento įvertinimo apskaičiavimas.
- Studentų suskirstymas į dvi grupes pagal galutinį įvertinimą.
- Rezultatų rūšiavimas ir įrašymas į failus.
- Galimybė pasirinkti `std::vector` arba `std::list`.
- Trijų skirtingų studentų skirstymo strategijų realizacijos.
- Automatinis abiejų konteinerių ir visų trijų strategijų našumo palyginimas.

## Naudojamos technologijos

- C++
- C++17
- `std::vector`
- `std::list`
- `std::chrono` vykdymo laikui matuoti
- CMake projekto kompiliavimui

## Kompiuterio techninės charakteristikos

Našumo testai atlikti naudojant šią techninę įrangą:

| Komponentas | Specifikacija |
|---|---|
| Procesorius | Intel Core i5-6440HQ |
| Bazinis procesoriaus dažnis | 2,60 GHz |
| Procesoriaus branduoliai | 4 |
| Loginiai procesoriai | 4 |
| Operatyvioji atmintis | 8 GB DDR4 |
| RAM dažnis | 2133 MHz |
| Diskas | SK hynix SC300 M.2 2280 |
| Disko talpa | 256 GB |
| Disko tipas | SSD |

| Procesorius | Operatyvioji atmintis | Diskas |
|---|---|---|
| <img src="docs/CPU.png" alt="Procesoriaus informacijos ekrano nuotrauka" width="300"> | <img src="docs/RAM.png" alt="Atminties informacijos ekrano nuotrauka" width="300"> | <img src="docs/SSD.png" alt="Disko informacijos ekrano nuotrauka" width="300"> |

## Studentų skirstymo strategijos

Programoje realizuotos trys studentų skirstymo į dvi grupes strategijos.

### 1 strategija – kopijavimas į du naujus konteinerius

Studentai pereinami ir pagal galutinį įvertinimą nukopijuojami į du naujus konteinerius: silpnesnių ir stipresnių studentų grupes.

Pradinis konteineris išsaugomas, todėl studentų duomenys lieka ir pradiniame, ir naujuose konteineriuose.

### 2 strategija – silpnesnių studentų perkėlimas

Silpnesni studentai perkeliami į atskirą konteinerį, o stipresni studentai lieka pradiniame konteineryje.

Ši strategija leidžia išvengti stipresnių studentų kopijavimo į papildomą konteinerį.

### 3 strategija – optimizuotas skirstymas

Šioje strategijoje naudojami efektyvesni konteinerių metodai:

- `std::vector` atveju naudojamas `std::partition` ir elementų perkėlimas.
- `std::list` atveju naudojamas `splice()` metodas, leidžiantis perkelti elementus nekurti jų kopijų.

Po skirstymo pradinis konteineris išvalomas, o studentai išsaugomi atskiruose grupių konteineriuose.

## Našumo testavimo metodika

Buvo palyginti du konteineriai:

- `std::vector<Studentas>`
- `std::list<Studentas>`

Kiekvienam konteineriui išbandytos visos trys studentų skirstymo strategijos.

Testavimui naudoti penki skirtingi duomenų kiekiai:

| Studentų skaičius |
|---:|
| 1 000 |
| 10 000 |
| 100 000 |
| 1 000 000 |
| 10 000 000 |

Kiekvienas testas pakartotas 5 kartus. Galutiniams rezultatams apskaičiuoti naudotas penkių pakartojimų aritmetinis vidurkis.

Abiem konteineriams naudoti tie patys sugeneruoti duomenų failai, todėl palyginimas atliktas naudojant vienodus studentų duomenis.

Buvo matuojamas šių operacijų vykdymo laikas:

1. Duomenų nuskaitymas iš failo.
2. Studentų suskirstymas į dvi grupes.
3. Studentų rūšiavimas.
4. Rezultatų įrašymas į failus.

Duomenų failų generavimo laikas matuotas atskirai ir neįtrauktas į konteinerių operacijų palyginimą.

Rūšiavimui naudojami skirtingi metodai:

- `std::vector` atveju – `std::sort()`.
- `std::list` atveju – konteinerio metodas `.sort()`.

Visi laiko rezultatai pateikiami sekundėmis. Lentelėse naudojami penkių pakartojimų vidurkiai.

## Duomenų failų generavimo laikas

| Studentų skaičius | Generavimo laikas (s) |
|---:|---:|
| 1 000 | 0,004 |
| 10 000 | 0,021 |
| 100 000 | 0,199 |
| 1 000 000 | 2,347 |
| 10 000 000 | 24,469 |

Didėjant studentų skaičiui, didėja ir duomenų failo generavimo trukmė.

## Našumo testavimo rezultatai

Toliau pateiktose lentelėse nurodyti penkių pakartojimų vidurkiai. Kiekvienoje lentelėje pateikiami abiejų konteinerių ir visų trijų strategijų rezultatai.

### Duomenų nuskaitymas

| Studentų skaičius | vector S1 | vector S2 | vector S3 | list S1 | list S2 | list S3 |
|---:|---:|---:|---:|---:|---:|---:|
| 1 000 | 0,003894 | 0,003267 | 0,004065 | 0,003983 | 0,003540 | 0,003831 |
| 10 000 | 0,032478 | 0,033080 | 0,036071 | 0,030998 | 0,032531 | 0,030201 |
| 100 000 | 0,331010 | 0,363364 | 0,309123 | 0,341658 | 0,364734 | 0,332148 |
| 1 000 000 | 3,184919 | 3,162438 | 3,072726 | 3,248940 | 3,164322 | 3,165545 |
| 10 000 000 | 32,443308 | 38,670307 | 36,805732 | 33,677227 | 36,345650 | 36,634729 |

### Studentų grupavimas

| Studentų skaičius | vector S1 | vector S2 | vector S3 | list S1 | list S2 | list S3 |
|---:|---:|---:|---:|---:|---:|---:|
| 1 000 | 0,000262 | 0,000073 | 0,000202 | 0,000237 | 0,000060 | 0,000027 |
| 10 000 | 0,002319 | 0,001427 | 0,001317 | 0,002681 | 0,000631 | 0,000266 |
| 100 000 | 0,024310 | 0,013113 | 0,013293 | 0,036388 | 0,011324 | 0,006533 |
| 1 000 000 | 0,272548 | 0,122478 | 0,160821 | 0,326880 | 0,099512 | 0,065914 |
| 10 000 000 | 3,956357 | 1,342856 | 2,101717 | 4,919109 | 1,175207 | 0,662061 |

### Studentų rūšiavimas

| Studentų skaičius | vector S1 | vector S2 | vector S3 | list S1 | list S2 | list S3 |
|---:|---:|---:|---:|---:|---:|---:|
| 1 000 | 0,000493 | 0,000453 | 0,000542 | 0,000344 | 0,000313 | 0,000339 |
| 10 000 | 0,005585 | 0,005652 | 0,007383 | 0,004653 |

## Programos įdiegimas ir kompiliavimas

### Reikalavimai

- C++17 palaikantis kompiliatorius (GCC, Clang arba MSVC).
- CMake 3.16 arba naujesnė versija.

### Kompiliavimas naudojant CMake

1. Atsisiųskite arba klonuokite projekto repozitoriją.
2. Atidarykite terminalą pagrindiniame projekto aplanke.
3. Sukonfigūruokite projektą:

```bash
cmake -S . -B build
```

4. Sukompiliuokite programą:

```bash
cmake --build build --config Release
```

### Programos paleidimas

**Windows (Visual Studio):**

```powershell
.\build\Release\programa.exe
```

**Windows (MinGW arba GCC):**

```powershell
.\build\programa.exe
```

**Linux / macOS:**

```bash
./build/programa
```
