# SmartMoney | Programi i bashkuar

**Grupi 12 · FIEK · Universiteti i Prishtinës “Hasan Prishtina”**  
Veglat bazë softuerike · Prof. Ass. Dr. Besmir Sejdiu

Ky simulim edukativ përdor të dhëna provuese. PIN-i shihet gjatë shtypjes. Mos përdorni kredenciale ose të dhëna bankare reale.

## Kompajlimi

Hapni PowerShell në këtë dosje. MinGW-w64 UCRT64 duhet të jetë në PATH, zakonisht në `C:\msys64\ucrt64\bin`. Biblioteka e Windows për verifikimin e PIN-it lidhet me `-lbcrypt`.

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o SmartMoney.exe -lbcrypt
.\SmartMoney.exe
```

Opsionet `--demo` dhe `--pa-animacione` mund të përdoren bashkë. Në menynë e hyrjes **3** hap profilet provuese Vigan, Alketa, Alina dhe Albiana me PIN fillestar `2468`. Brenda kësaj mënyre, **3** kërkon konfirmim për rivendosje dhe **0** kthehet te profilet e zakonshme. **4** kontrollon animacionin e kyçjes.

## Menyja pas kyçjes

| Zgjedhja | Rezultati |
|---|---|
| 1 dhe 2 | Depozitim dhe tërheqje në EUR. Pranohen `12`, `12.5` dhe `12,50`. |
| 3 dhe 4 | Shpenzim në një nga tetë kategoritë ose transferim te një profil tjetër pas konfirmimit. |
| 5 dhe 6 | Historiku me ID dhe kërkimi sipas kategorisë. |
| 7 | Objektivi i bilancit dhe deri në pesë synime të emërtuara. Paratë e rezervuara zbriten nga bilanci i lirë. Fshirja e synimit i kthen ato. |
| 8 | Raporti i plotë ose mujor në formatin `VVVV-MM`, me rend rritës ose zbritës. |
| 9 dhe 0 | Shkyçje nga profili dhe mbyllje e programit. |
| 10 | Profili, PIN-i, buxheti, kartela, grafikët, asistenti, njoftimet, faturat dhe kërkimi i detajuar. |

Buxheti paralajmëron kur arrihet limiti. Limiti ditor i kartelës bllokon pagesën që e tejkalon. Shpenzimet me kartelë përfshihen në raport një herë. Data merret nga kompjuteri. Te **10 → 9** kombinoni ID-në, palën, periudhën, kategorinë, llojin dhe intervalin e shumave. Te **10 → 8** vendosni një ID nga historiku, për shembull `1-4`, për të parë ose ruajtur faturën TXT.

## Provë me dy profile

Regjistroni Arta dhe Beni, secilin me PIN katërshifror të konfirmuar. Hyni si Arta dhe ndiqni tabelën.

| Veprimi | Bilanci i Artës |
|---|---:|
| Depozitoni 100.00 EUR | 100.00 EUR |
| Tërhiqni 5.50 EUR | 94.50 EUR |
| Dërgoni 20.00 EUR te Beni dhe konfirmoni | 74.50 EUR |
| Regjistroni 15.00 EUR te Ushqim | 59.50 EUR |

Vendosni objektivin 100.00 EUR. Progresi është **59.50%**. Në raport ka katër veprime dhe një shpenzim. Pas shkyçjes hyni si Beni dhe kontrolloni marrjen e 20.00 EUR. Rihapeni programin në të njëjtën dosje për të kontrolluar ruajtjen.

## Kufijtë dhe ruajtja

- Deri në 20 profile dhe 200 veprime për profil. Kur historiku mbushet, veprimet e reja financiare refuzohen. Shuma e bilancit të lirë dhe fondeve të rezervuara kufizohet në 100 000.00 EUR për profil.
- Pas tri PIN-eve të pasakta radhazi, profili bllokohet për 60 sekonda. Windows llogarit verifikuesin me PBKDF2-HMAC-SHA256 dhe një kripë të rastësishme për çdo PIN.
- `Ruajtja.h` përdor skedarët lokalë `smart-profile.txt` dhe `smart-prove.txt`. Të dhënat financiare ruhen si tekst. Programi shkruan një skedar të përkohshëm dhe mban versionin paraprak me prapashtesën `.bak`. Për rikthim, mbyllni programin, mbani një kopje të skedarit aktual dhe kopjoni versionin rezervë te emri fillestar.
- Formati i këtij projekti është i veçantë. Skedarët e versionit origjinal nuk importohen. Faturat ruhen në dosjen e punës. Mbajeni vetëm një instancë të hapur.

[Rolet dhe degët](../README.md) · [Shpjegimi për prezantim](../Shpjegimi.md)
