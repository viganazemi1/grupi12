# SmartMoney · grupi12

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)
[![Windows C++17](https://github.com/viganazemi1/grupi12/actions/workflows/cpp-build.yml/badge.svg?branch=feature-user)](https://github.com/viganazemi1/grupi12/actions/workflows/cpp-build.yml)

SmartMoney është një portofol demonstrues në terminal, i zhvilluar si projekt universitar në FIEK. Ekipi përdor C++17 për të ushtruar modelimin e të dhënave, llogaritjet në cent, testimin e moduleve dhe bashkëpunimin me Git. Ky repository mbledh modulet me PR të veçanta. Udhëzimet për aplikacionin e plotë vlejnë kur main.cpp dhe të katër modulet janë integruar.

## Çfarë bën aplikacioni

- Regjistron profile dhe kontrollon hyrjen me PIN.
- Menaxhon bilancin, buxhetet mujore, limitet dhe kartelën virtuale demonstrative.
- Regjistron transferimet dhe shpenzimet, filtron historikun dhe eksporton fatura.
- Paraqet statistika mujore, grafikë, progresin e kursimeve dhe një demonstrim të veçuar.

## Ekipi

| Anëtari | Dega | Përgjegjësia |
|---|---|---|
| [Vigan Azemi](https://github.com/viganazemi1) | feature-user | Profilet, paneli, integrimi dhe testimi përfundimtar |
| [Alina Bajrami](https://github.com/alinabajrami08) | feature-account | Llogaria, buxheti, kartela dhe limitet |
| [Alketa Gashi](https://github.com/Alketagashi22) | feature-transactions | Transaksionet, kërkimi, faturat dhe njoftimet |
| [Albiana Bilalli](https://github.com/albianabilalli09) | feature-reports | Raportet, grafikët dhe synimet |

## Ndërtimi dhe përdorimi

Në Windows 11 instaloni Git dhe MinGW-w64 UCRT64. Shtoni dosjen bin të MinGW në PATH dhe kontrolloni `g++ --version` në PowerShell. VS Code mund të hapë rrënjën e repository-t.

```powershell
git clone https://github.com/viganazemi1/grupi12.git
cd grupi12
code .
```

Për versionin e integruar:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o SmartMoney.exe -lbcrypt
.\SmartMoney.exe --demo
```

Shembull prove: depozito 100.00 EUR, transfero 20.00 EUR te profili i dytë dhe regjistro 15.00 EUR për ushqim. Bilanci i lirë i dërguesit duhet të jetë 65.00 EUR dhe marrësi duhet të ketë marrë 20.00 EUR. Përdor profile demonstrimi dhe kontrollo historikun pas rinisjes.

## Testimi

Në një degë moduli ekzekutoni testin përkatës. Script-i i CI zbulon modulet e pranishme, kompajlon secilin test veçmas me warnings si gabime dhe, kur gjen main.cpp, kërkon të katër modulet dhe provon nisjen e programit.

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .github/scripts/test.ps1
```

## Arkitektura

```mermaid
flowchart TD
    CLI["main.cpp · ndërfaqja"] --> U[User.h]
    CLI --> A[Account.h]
    CLI --> T[Transaction.h]
    CLI --> R[Report.h]
    U --> D["Data.h · model i përbashkët"]
    A --> D
    T --> D
    R --> D
    CLI --> S[Storage.h]
    S --> D
    S --> F["Skedarët lokalë"]
```

## Degët dhe Pull Requests

```mermaid
flowchart TD
    M["main · baza e përbashkët"] --> U["Vigan · feature-user"]
    M --> A["Alina · feature-account"]
    M --> T["Alketa · feature-transactions"]
    M --> R["Albiana · feature-reports"]
    U --> P1["PR për User"]
    A --> P2["PR për Account"]
    T --> P3["PR për Transaction"]
    R --> P4["PR për Report"]
    P1 & P2 & P3 & P4 --> C["Teste dhe code review"]
    C --> G["Merge me miratim në main"]
    G --> I["PR për integrimin e panelit"]
    I --> V["Review dhe versioni final"]
```

Struktura e integruar përmban main.cpp, Data.h, User.h, Account.h, Transaction.h, Report.h, Storage.h dhe ndihmësit e terminalit. Dosja `tests/` mban katër testet individuale, `docs/` dokumentacionin dhe `.github/` workflow-n, script-in dhe modelet për issues e PR. Skedarët e të dhënave dhe ekzekutuesit përjashtohen nga Git.

[Arkitektura](docs/Architecture.md) · [Rolet](docs/TeamRoles.md) · [Rrjedha e Git](docs/GitWorkflow.md) · [Kontributet](CONTRIBUTING.md) · [Prezantimi](docs/Presentation.md) · [Ndryshimet](CHANGELOG.md)
