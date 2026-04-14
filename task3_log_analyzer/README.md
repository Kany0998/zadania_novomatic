# Task 3: Zaawansowany Analizator LogÛw

Konsolowa aplikacja do przetwarzania, analizy i filtrowania plikÛw z logami systemowymi.

## Wymagania

- CMake 3.15+
- Conan 2.x
- Kompilator C++14 (MSVC, GCC, Clang)

## Budowanie

```bash
cd task3_log_analyzer
mkdir build
cd build
conan install .. --output-folder=. --build=missing
cmake --preset conan-default ..
cmake --build . --config Release
```

## Uruchomienie

```bash
.\Release\log_analyzer.exe <sciezka_do_pliku_logow>
```

Przyk≥ad:
```bash
.\Release\log_analyzer.exe D:\NOVOMATIC\task3_log_analyzer\data\logs.txt
```

```bash
.\Release\log_analyzer_tests.exe
```

## Sk≥adnia zapytaÒ

Program przyjmuje zapytania w nastÍpujπcym formacie:

| Filtr | Sk≥adnia | Przyk≥ad |
|---|---|---|
| Poziom logowania | `LOG_LEVEL="wartoúÊ"` | `LOG_LEVEL="ERROR"` |
| èrÛd≥o | `SOURCE="wartoúÊ"` | `SOURCE="AuthService"` |
| WiadomoúÊ | `MESSAGE="wartoúÊ"` | `MESSAGE="Transaction"` |
| Przedzia≥ czasu | `TIMESTAMP od "..." do "..."` | `TIMESTAMP od "2023-10-25T10:00:00" do "2023-10-25T10:10:00"` |

Filtry moøna ≥πczyÊ w dowolne kombinacje w jednej linii.

Specjalne komendy:
- `all` ó wyúwietla wszystkie logi
- `exit` ó koÒczy program

