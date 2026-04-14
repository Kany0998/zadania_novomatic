# Task 1: System Obs³ugi Biletomatu

Aplikacja klient-serwer symuluj¹ca dzia³anie biletomatu z obs³ug¹ wielu u¿ytkowników oraz mechanizmem wydawania reszty.

## Wymagania

- CMake 3.15+
- Conan 2.x
- Kompilator C++14 (MSVC, GCC, Clang)

## Budowanie

```bash
cd task1_biletomat
mkdir build
cd build
conan install .. --output-folder=. --build=missing
cmake --preset conan-default ..
cmake --build . --config Release
```

## Uruchomienie

Serwer
```bash
.\Release\biletomat_server.exe
```

KLient
```bash
.\Release\biletomat_client.exe
```

Testy
```bash
.\Release\biletomat_tests.exe
```