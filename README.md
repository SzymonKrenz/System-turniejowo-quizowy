# System-turniejowo-quizowy

Projekt na przedmiot **Zaawansowane programowanie obiektowe** (2026/2027).

System turniejowo-quizowy przeznaczony do obsługi teleturniejów i konkursów drużynowych z fizycznymi przyciskami („buzzerami”). Projekt składa się z dwóch współpracujących modułów:
- **`RPi_Server`** – napisany w **C++20** silnik domenowy i aplikacja serwerowa zarządzająca drużynami, pulą pytań z pliku JSON, stanem rundy (`IDLE`, `ACTIVE`, `LOCKED`), arbitrażem zgłoszeń (*kto pierwszy wciśnie przycisk*) oraz naliczaniem punktów według wybranej strategii punktacji.
- **`ESP32_Node`** – oprogramowanie układowe (PlatformIO / Arduino C++) dla bezprzewodowych przycisków drużynowych opartych na mikrokontrolerze **ESP32**, obsługujące eliminację drgań styków (*debouncing*), połączenie Wi-Fi, wysyłanie sygnału `BUZZ` przez WebSocket oraz zdalne sterowanie diodą sygnalizacyjną LED.

---

## Główne funkcje

- **Zarządzanie drużynami (`Team`, `QuizEngine`)** – rejestracja i usuwanie drużyn z kontrolą unikalności nazw, śledzenie stanu połączenia przycisków oraz bieżącego wyniku punktowego.
- **Maszyna stanów rundy (`GameState`)** – przejścia pomiędzy stanami oczekiwania (`IDLE`), aktywnego nasłuchiwania na przyciski (`ACTIVE`) oraz blokady po pierwszym zgłoszeniu drużyny (`LOCKED`).
- **Bank pytań z separacją widoków (`QuestionBank`, `Question`)** – wczytywanie i rygorystyczna walidacja puli pytań z pliku JSON (`RPi_Server/data/questions.json`), oznaczanie wykorzystanych pytań oraz generowanie osobnych reprezentacji JSON dla ekranu publicznego (bez poprawnej odpowiedzi) i panelu prowadzącego (z pełnymi odpowiedziami).
- **Wymienne strategie punktacji (`IScoringStrategy`)** – polimorficzne naliczanie punktów w trybie standardowym (`StandardScoringStrategy` – brak punktów ujemnych) lub turniejowym z karą procentową za błędną odpowiedź (`PenaltyScoringStrategy`).
- **Hierarchia wyjątków domenowych (`QuizException`)** – spójna obsługa błędów walidacji, brakujących encji oraz niedozwolonych przejść stanu pytań i drużyn.

---

## Wymagania i wspierane platformy

Docelowe platformy dla gotowych paczek wydań budowanych automatycznie przez pipeline CI/CD:
- **Linux x86_64** (archiwum `.tar.gz`)
- **Windows x86_64** (archiwum `.zip` ze statycznie zlinkowanym plikiem wykonywalnym `.exe`)

Wymagania do samodzielnego zbudowania projektu ze źródeł:
- **CMake** w wersji minimum `3.16`
- Kompilator obsługujący standard **C++20** (`GCC 11+`, `Clang 14+` lub `MSVC 2022`)
- Dostęp do sieci podczas pierwszej konfiguracji CMake (`FetchContent` pobiera automatycznie biblioteki `nlohmann/json v3.12.0` oraz `GoogleTest v1.17.0`)
- *(Opcjonalnie, dla modułu sprzętowego `ESP32_Node`)* **PlatformIO Core / IDE**

---

## Budowanie, uruchomienie i testy

### 1. Budowanie projektu (`RPi_Server`)

Z katalogu głównego repozytorium wykonaj:

```bash
cmake -S RPi_Server -B RPi_Server/build -DCMAKE_BUILD_TYPE=Release
cmake --build RPi_Server/build --config Release --parallel
```

### 2. Uruchomienie programu

Ze zbudowanego katalogu roboczego:

```bash
# Linux / macOS
./RPi_Server/build/quiz_server

# Windows (PowerShell)
.\RPi_Server\build\quiz_server.exe
```

Z gotowej paczki wydania (pobranej z zakładki **Releases**):
1. Rozpakuj archiwum `system-turniejowo-quizowy-vX.Y.Z-windows-x64.zip` (Windows) lub `system-turniejowo-quizowy-vX.Y.Z-linux-x64.tar.gz` (Linux).
2. Uruchom plik wykonywalny `quiz_server.exe` (Windows) lub `./quiz_server` (Linux) z rozpakowanego katalogu (w katalogu znajduje się również folder `data/questions.json`). Opcjonalnie możesz podać ścieżkę do własnego pliku z pytaniami jako pierwszy argument wiersza poleceń.

### 3. Uruchomienie testów jednostkowych (jednym poleceniem)

Po zbudowaniu projektu wszystkie testy jednostkowe GoogleTest uruchamia się jednym poleceniem:

```bash
ctest --test-dir RPi_Server/build --output-on-failure
```

### 4. Konfiguracja węzła sprzętowego (`ESP32_Node`)

1. Skopiuj plik szablonu `ESP32_Node/include/secrets.hpp.example` jako `ESP32_Node/include/secrets.hpp`.
2. Uzupełnij w nim parametry sieci Wi-Fi (`WIFI_SSID`, `WIFI_PASSWORD`) oraz adres serwera (`SERVER_IP`, `SERVER_PORT`).
3. Zbuduj i wgraj firmware za pomocą PlatformIO:
   ```bash
   pio run -d ESP32_Node --target upload
   ```

---

## Diagram klas

```mermaid
classDiagram
    direction TB

    class GameState {
        <<enumeration>>
        IDLE
        ACTIVE
        LOCKED
    }

    class Team {
        -string name
        -int score
        -bool connected
        +Team(teamName: string)
        +getName() string
        +getScore() int
        +addPoints(points: int) void
        +resetScore() void
        +isConnected() bool
        +setConnected(status: bool) void
        +toJson() json
    }

    class IScoringStrategy {
        <<interface>>
        +calculateScoreDelta(questionPoints: int, correctAnswer: bool)* int
        +getStrategyName()* string
    }

    class StandardScoringStrategy {
        +calculateScoreDelta(questionPoints: int, correctAnswer: bool) int
        +getStrategyName() string
    }

    class PenaltyScoringStrategy {
        -int penaltyPercent
        +PenaltyScoringStrategy(penaltyPercent: int)
        +getPenaltyPercent() int
        +calculateScoreDelta(questionPoints: int, correctAnswer: bool) int
        +getStrategyName() string
    }

    class QuizEngine {
        -map~string, Team~ teams
        -GameState state
        -optional~string~ activeTeam
        -unique_ptr~IScoringStrategy~ scoringStrategy
        +QuizEngine()
        +QuizEngine(strategy: unique_ptr~IScoringStrategy~)
        +getState() GameState
        +setScoringStrategy(strategy: unique_ptr~IScoringStrategy~) void
        +getScoringStrategy() IScoringStrategy
        +addTeam(teamName: string) void
        +removeTeam(teamName: string) void
        +hasTeam(teamName: string) bool
        +getTeam(teamName: string) Team
        +setTeamConnected(teamName: string, connected: bool) void
        +addPoints(teamName: string, points: int) void
        +evaluateAnswer(teamName: string, questionPoints: int, correctAnswer: bool) int
        +startRound() void
        +resetRound() void
        +handleBuzz(teamName: string) bool
        +getActiveTeam() optional~string~
        +toJson() json
    }

    class Question {
        +int id
        +string category
        +string text
        +string answer
        +int points
        +bool used
        +optional~string~ image
        +toBoardJson() json
        +toPublicJson() json
        +toHostJson() json
    }

    class QuestionBank {
        -map~int, Question~ questions
        -optional~int~ currentQuestionId
        +loadFromJson(j: json) void
        +loadFromFile(filePath: string) void
        +selectQuestion(id: int) void
        +clearCurrentQuestion() void
        +resetUsedFlags() void
        +hasQuestion(id: int) bool
        +getQuestion(id: int) Question
        +getCurrentQuestionId() optional~int~
        +size() size_t
        +toPublicJson() json
        +toHostJson() json
    }

    class QuizException {
        +QuizException(message: string)
    }
    class TeamNotFoundException
    class DuplicateTeamException
    class QuestionStateException
    class QuestionNotFoundException
    class InvalidQuestionDataException
    class InvalidArgumentException
    class DataLoadException

    IScoringStrategy <|.. StandardScoringStrategy
    IScoringStrategy <|.. PenaltyScoringStrategy
    QuizEngine *-- "0..*" Team : zarzadza
    QuizEngine *-- "1" IScoringStrategy : deleguje punktacje
    QuizEngine --> GameState : stan rundy
    QuestionBank *-- "0..*" Question : przechowuje

    QuizException <|-- TeamNotFoundException
    QuizException <|-- DuplicateTeamException
    QuizException <|-- QuestionStateException
    QuizException <|-- QuestionNotFoundException
    QuizException <|-- InvalidQuestionDataException
    QuizException <|-- InvalidArgumentException
    QuizException <|-- DataLoadException
```

---

## Mapa koncepcji obiektowych

| Koncepcja | Klasy i pliki | Uzasadnienie |
| --- | --- | --- |
| **Polimorfizm dynamiczny i klasa abstrakcyjna (Wzorzec Strategia)** | `IScoringStrategy`, `StandardScoringStrategy`, `PenaltyScoringStrategy` (`RPi_Server/include/ScoringStrategy.hpp`, `RPi_Server/src/ScoringStrategy.cpp`), `QuizEngine` (`RPi_Server/src/QuizEngine.cpp`) | Pozwala zmieniać reguły naliczania punktów w czasie działania programu (np. runda bez punktów ujemnych vs. runda finałowa z karą procentową) bez modyfikowania logiki klasy `QuizEngine`, która wywołuje metodę wirtualną przez interfejs `IScoringStrategy`. |
| **Hermetyzacja (enkapsulacja) i separacja widoków stanu** | `Team` (`RPi_Server/include/Team.hpp`), `QuizEngine` (`RPi_Server/include/QuizEngine.hpp`), `QuestionBank` (`RPi_Server/include/QuestionBank.hpp`) | Pola klas są prywatne, a każda modyfikacja wymusza zachowanie niezmienników klasowych (np. zakaz pustej nazwy drużyny, blokada ponownego wyboru zużytego pytania, ukrycie pola `answer` w metodzie `toPublicJson()` w odróżnieniu od `toHostJson()`). |
| **Dziedziczenie i hierarchia wyjątków domenowych** | `QuizException` oraz klasy pochodne: `TeamNotFoundException`, `DuplicateTeamException`, `QuestionStateException`, `QuestionNotFoundException`, `InvalidQuestionDataException`, `InvalidArgumentException`, `DataLoadException` (`RPi_Server/include/QuizExceptions.hpp`) | Wspólna klasa bazowa `QuizException` (dziedzicząca po `std::runtime_error`) umożliwia zarówno precyzyjne przechwytywanie konkretnych błędów biznesowych w testach i logice gry, jak i zbiorczą obsługę wszystkich błędów domenowych na granicy modułu. |
| **Kompozycja obiektów domenowych** | `QuizEngine` + `Team` (`RPi_Server/include/QuizEngine.hpp`), `QuestionBank` + `Question` (`RPi_Server/include/QuestionBank.hpp`) | Silnik gry jest właścicielem cyklu życia zarejestrowanych obiektów `Team`, a bank pytań zarządza kolekcją struktur `Question`, zapewniając atomową podmianę danych przy wczytywaniu pliku JSON (gwarancja silnej odporności na wyjątki). |
| **Zarządzanie zasobami RAII i semantyka przenoszenia (`std::unique_ptr`)** | `QuizEngine` (`RPi_Server/include/QuizEngine.hpp`, `RPi_Server/src/QuizEngine.cpp`), `QuestionBank::loadFromJson` (`RPi_Server/src/QuestionBank.cpp`) | Wykorzystanie `std::unique_ptr<IScoringStrategy>` oraz `std::move` jednoznacznie wyraża wyłączne prawo własności silnika do obiektu strategii i eliminuje ryzyko wycieków pamięci bez konieczności ręcznego wywoływania `delete`. |

---

## Rejestr użycia LLM

| Plik / fragment | Narzędzie | Do czego użyto i jak zweryfikowano |
| --- | --- | --- |
| `RPi_Server/include/QuestionBank.hpp`, `RPi_Server/src/QuestionBank.cpp`, `RPi_Server/tests/test_QuestionBank.cpp` | Gemini | Wygenerowany kod klasy banku pytań (wczytywanie i walidacja JSON, widoki publiczny i prowadzącego) oraz testów jednostkowych; przejrzano logikę i zweryfikowano przejściem testów `ctest` na danych poprawnych i brzegowych. |
| `RPi_Server/include/ScoringStrategy.hpp` (`IScoringStrategy`, `StandardScoringStrategy`, `PenaltyScoringStrategy`) | Gemini | Wyjaśnienie działania interfejsu czysto wirtualnego, polimorfizmu dynamicznego oraz wzorca Strategia w C++; działanie zweryfikowano integracją z `QuizEngine` oraz testami jednostkowymi. |
| `RPi_Server/tests/test_ScoringStrategy.cpp` | Gemini | Wygenerowany zestaw testów jednostkowych dla strategii punktacji i przypadków brzegowych; zweryfikowano uruchomieniem `ctest`. |
| `RPi_Server/CMakeLists.txt` (konfiguracja C++20, `FetchContent` dla `nlohmann/json` i `googletest`, biblioteka `quiz_core`, flagi kompilacji i target `quiz_server`) | Gemini | Konsultacje i doradztwo — kod pisany samodzielnie i poprawiany według wskazówek modelu; zweryfikowano kompilacją projektu lokalnie oraz w pipeline CI. |
| `RPi_Server/CMakeLists.txt` (statyczne linkowanie `-static` dla MinGW oraz wspólny target testów `quiz_tests` z `gtest_discover_tests`) | Gemini | Wygenerowany fragment konfiguracji CMake użyty bez zmian; zweryfikowano budowaniem paczki wydania oraz uruchomieniem wszystkich testów jednym poleceniem `ctest`. |
| `ESP32_Node/src/main.cpp` | Gemini | Doradztwo i wyjaśnienie działania połączenia Wi-Fi, komunikacji WebSocket oraz obsługi zdarzeń — kod napisany samodzielnie; zweryfikowano kompilacją w PlatformIO oraz testami sprzętowymi przycisku i diody LED. |
| `README.md` | Gemini | Wygenerowana dokumentacja projektu (opis funkcji, instrukcje budowania i testowania, diagram klas Mermaid, mapa koncepcji obiektowych); zweryfikowano zgodność ze strukturą kodu oraz poprawność renderowania na GitHubie. |
