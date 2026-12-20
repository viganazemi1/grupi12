# SmartMoney · Grupi 12

**Universiteti i Prishtinës “Hasan Prishtina”**  
Fakulteti i Inxhinierisë Elektrike dhe Kompjuterike  
Lënda – Veglat bazë softuerike  
Profesori – Prof. Ass. Dr. Besmir Sejdiu

SmartMoney është një simulim edukativ në C++ për menaxhimin e financave personale. Punon në terminalin e Windows me të dhëna provuese. Përdorni vetëm emra dhe PIN-e fiktive.

[Programi i bashkuar](5-main/) · [Udhëzuesi i përdorimit](5-main/README.md) · [Shpjegimi për prezantim](Shpjegimi.md)

## Nisja në VS Code

Hapni dosjen `SmartMoney-Simple`. Në terminalin PowerShell kontrolloni që MinGW-w64 është në PATH dhe kompajloni programin.

```powershell
g++ --version
Set-Location 5-main
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o SmartMoney.exe -lbcrypt
.\SmartMoney.exe
```

Me `5-main/main.cpp` të hapur, edhe **Ctrl+Shift+B** e kompajlon programin. Për një prezantim të shpejtë zgjidhni **3**, pastaj **2** dhe hyni si `Vigan` me PIN `2468`. Bilanci fillestar është **500.00 EUR**.

## Ndarja e punës

| Anëtari | Dega | Dosja dhe përgjegjësia |
|---|---|---|
| Vigan Azemi (lider) | `feature-user` | [Përdoruesit](1-feature-user/), kyçja, menyja dhe integrimi në `main` |
| Alketa Gashi | `feature-account` | [Llogaria](2-feature-account/), bilanci, depozitimi dhe tërheqja |
| Alina Bajrami | `feature-transactions` | [Transaksionet](3-feature-transactions/), transferimet dhe historiku |
| Albiana Bilalli | `feature-reports` | [Raportet](4-feature-reports/), statistikat dhe kursimet |

Çdo dosje ka një `main.cpp` më vete. Përdorni të njëjtën komandë kompajlimi nga dosja përkatëse. Katër programet individuale mbajnë profilet në kujtesë deri në dalje. Vetëm versioni i bashkuar i ruan profilet në disk.

## Puna në GitHub

Dosjet janë përgatitur për degët e tabelës. Arkivi nuk përmban historik Git. Në klonin tuaj, kontrolloni me `git status -sb` dhe `git branch -a` se ku ndodheni. Nëse dega ekziston, kaloni tek ajo me `git switch feature-account`, për shembull. Për një degë të re nisuni nga `main` i përditësuar dhe përdorni `git switch -c feature-account`.

1. Secili rishikon modulin e vet dhe provon `main.cpp` në dosjen individuale.
2. Kontrolloni ndryshimet me `git diff`. Shtoni vetëm skedarët e synuar me `git add`. Bëni commit nga llogaria juaj dhe hapni një Pull Request drejt `main` pas publikimit të degës.
3. Gjatë integrimit, Vigani përditëson në `5-main` skedarët përkatës `.h`, kontrollon që kopjet e `Data.h` përputhen dhe ruan një pikë hyrëse të vetme në këtë dosje. Përsëritni provën me dy profile para bashkimit.

Skedarët e gjeneruar, faturat dhe kopjet rezervë përjashtohen nga Git.
