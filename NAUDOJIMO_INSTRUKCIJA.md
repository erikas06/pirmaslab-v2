# Studentų rezultatų apdorojimo programa v3.0

## Diegimas

1. Paleiskite `Setup-v3.0.exe`.
2. Patvirtinkite Windows administratoriaus teisių užklausą.
3. Diegiklis įrašo programą ir jos DLL modulį į `C:\Program Files\VU\Vardenis-Pavardenis`.
4. Pasirinktinai palikite pažymėtą darbalaukio nuorodos kūrimą. Nuoroda į Start meniu sukuriama automatiškai: **VU → Vardenis-Pavardenis**.

Programa registruojama Windows įdiegtų programų sąraše. Pašalinti ją galima per **Nustatymai → Programėlės → Įdiegtos programėlės** (arba **Valdymo skydas → Programos ir funkcijos**) pasirinkus programą ir **Pašalinti**.

Galutinio balo skaičiavimas vykdomas atskirame `balai.dll` modulyje, kurį programa naudoja paleidimo metu. Windows programos manifestas prašo administratoriaus teisių ir paleidžiant pačią programą. Tai leidžia programai rašyti jos darbo aplanke, esančiame `Program Files`.

## Darbo pradžia

Paleiskite programą iš Start meniu arba darbalaukio. Patvirtinus UAC užklausą, konsolėje pasirinkite:

1. `std::vector` darbo režimą;
2. `std::list` darbo režimą; arba
3. automatinį našumo palyginimą.

Darbo režime galima įvesti studentus, nuskaityti arba generuoti duomenų failą, padalinti studentus į grupes ir išsaugoti surikiuotus rezultatus. Galutinį balą galima skaičiuoti pagal namų darbų vidurkį arba medianą.

Įvesties failo eilutėje pateikite vardą, pavardę, vieną ar daugiau namų darbų pažymių ir egzamino pažymį, atskirtus tarpais. Programa sukuria `maziaukieti.txt`, `kieti.txt` ir `galutiniai_rezultatai.txt` darbo aplanke.

## Pašalinimas

Atidarykite Windows įdiegtų programų sąrašą ir pašalinkite **Studentų rezultatų apdorojimo programą v3.0**. Pašalinimo programa pašalina įdiegtą vykdomąjį failą ir Start meniu nuorodą. Darbalaukio nuoroda taip pat pašalinama.

## Kompiliavimas ir diegiklio surinkimas iš šaltinių

Reikia CMake 3.16+, C++17 kompiliatoriaus ir Inno Setup 6.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
& "C:\Program Files (x86)\Inno Setup 6\ISCC.exe" installer\setup.iss
```

Diegiklio failas sukuriamas `installer\output\Setup-v3.0.exe`.
