#ifndef BALAI_H
#define BALAI_H

#include <cstddef>

#ifdef _WIN32
#ifdef BALAI_DLL_BUILD
#define BALAI_API __declspec(dllexport)
#else
#define BALAI_API __declspec(dllimport)
#endif
#else
#define BALAI_API
#endif

extern "C" BALAI_API double apskaiciuotiGalutiniBala(
    const int* namuDarbai,
    std::size_t kiekis,
    int egzaminoPazymys,
    int naudotiMediana);

#endif
