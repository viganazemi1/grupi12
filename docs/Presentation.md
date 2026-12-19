# SmartMoney para profesorit

Nga rrënja e versionit të integruar, nisni `.\SmartMoneyTerminal.exe --demo`. Nëse dëshironi ta përsëritni skenarin, përdorni **[3] Rivendos demonstrimin** përpara kyçjes. Hyni si **Vigan** me PIN-in demonstrues që shfaqet në menynë hyrëse. Të njëjtin PIN kanë Alina, Alketa dhe Albiana. Të katër profilet dhe historiku i tre muajve ruhen te `data-demo`.

## 1. Vigan Azemi · viganazemi1 · feature-user

Hap demonstrimin dhe shpjego si ndryshon dosja e ruajtjes. Në panel identifiko bilancin e lirë, fondet e rezervuara, buxhetin e muajit dhe tri lëvizjet e fundit. Trego ID-në e profilit dhe kohën lokale. Shpjego vargun e profileve, kërkimin me cikël, `Profil*` për sesionin dhe konfirmimin e PIN-it. Në `Demo.h` trego se gjeneratori përdor të njëjtat metoda për depozita, shpenzime e kursime si menyja. Prezanto mënyrën pa animacione dhe përgjegjësinë për integrimin e PR-ve.

## 2. alinabajrami08 · feature-account

Hap **[12] Buxheti mujor** dhe cakto 400.00 EUR. Paneli llogarit shumën e mbetur nga shpenzimet e muajit. Krahaso shiritin e përgjithshëm me limitin e Ushqimit. Në **[13] Kartela virtuale**, cakto limitin ditor 10.00 EUR, ngrije kartelën dhe provo një pagesë 6.00 EUR. Aktivizoje sërish dhe paguaj 6.00 EUR. Një pagesë tjetër 5.00 EUR refuzohet, sepse totali ditor do të ishte 11.00 EUR. Trego shumën realisht të paguar dhe shpjego pse bilanci e limiti kontrollohen përpara regjistrimit.

## 3. Alketagashi22 · feature-transactions

Dërgo 20.00 EUR nga Vigan te Alina. Lexo në faturë ID-në, palët, shumën dhe kohën. Te **[17] Faturat**, përdor ID-në e saposhfaqur për të ruajtur kopjen TXT. Te **[7] → [3]**, kërko palën Alina, zgjidh llojin Derguar, vendos minimumin 20.00 EUR dhe rendit sipas datës. Shpjego si çdo kusht përjashton rreshtat e papërshtatshëm dhe si renditet një kopje e rezultateve. Hyr si Alina, hap **[16] Njoftimet** dhe shëno mesazhin e marrjes si të lexuar.

## 4. albianabilalli09 · feature-reports

Te **[9] Synimet**, krijo një synim «Libra» prej 30.00 EUR. Rezervo 20.00 EUR dhe pastaj edhe 10.00 EUR. Paneli tregon 30.00 EUR më pak të lira dhe 30.00 EUR më shumë të rezervuara. Në qendrën e njoftimeve shfaqet realizimi. Tërhiq 5.00 EUR dhe fshi synimin për të kthyer edhe 25.00 EUR të mbetura. Te **[14] Grafikët**, krahaso tre muajt në të njëjtën shkallë. Kursimet mujore janë rezervimet minus tërheqjet nga synimet. Te **[15] Asistenti**, lidh kategorinë kryesore dhe ndryshimin nga muaji i kaluar me shifrat e raportit.

## Mbyllja

Rinisni demonstrimin pa e rivendosur. Kontrolloni faturën, statusin e njoftimit dhe bilancet pas rinisjes. Secili anëtar mund të kompajlojë dhe të shfaqë testin e vet nga dosja individuale. Komandat e ndërtimit dhe të Git-it janë në [README.md](../README.md).
