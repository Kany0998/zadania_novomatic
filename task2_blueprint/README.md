# Task 2: Blueprint Auto Layout

Aplikacja wizualizuj¹ca graf blueprintów z automatycznym rozmieszczaniem wêz³ów (Auto-Layout).

## Wymagania

- CMake 3.15+
- Conan 2.x
- Kompilator C++14 (MSVC, GCC, Clang)

## Budowanie

```bash
cd task2_blueprint
mkdir build
cd build
conan install .. --output-folder=. --build=missing
cmake --preset conan-default ..
cmake --build . --config Release
```

## Uruchomienie

```bash
.\Release\blueprint_layout.exe
```

Lub z w³asnym plikiem JSON:
```bash
.\Release\blueprint_layout.exe <sciezka_do_pliku.json>
```

## Format pliku wejœciowego JSON

Wszystkie wêz³y mog¹ mieæ wspó³rzêdne x=0, y=0 — algorytm sam je wyliczy.

```json
{
    "nodes": [
        { "id": 1, "name": "Event BeginPlay", "x": 0, "y": 0 },
        { "id": 2, "name": "Branch", "x": 0, "y": 0 },
        { "id": 3, "name": "Play Sound (True)", "x": 0, "y": 0 },
        { "id": 4, "name": "Spawn Actor (False)", "x": 0, "y": 0 }
    ],
    "edges": [
        { "from": 1, "to": 2 },
        { "from": 2, "to": 3 },
        { "from": 2, "to": 4 }
    ]
}
```

## Algorytm Auto-Layout

Algorytm dzia³a w trzech krokach:

1. **findRoots** — znajduje wêz³y startowe (bez rodziców)
2. **assignLayers** — BFS od rootów, ka¿dy wêze³ dostaje numer kolumny
3. **compute** — oblicza wspó³rzêdne x i y na podstawie warstw

## Sterowanie

- `ESC` — zamknij aplikacjê
- Zamkniêcie okna — koñczy program

## Testy

```bash
.\Release\blueprint_tests.exe
```