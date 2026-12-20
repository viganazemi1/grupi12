# Si ta prezantojmë SmartMoney

**Grupi 12 · Veglat bazë softuerike · FIEK**  
Universiteti i Prishtinës “Hasan Prishtina”  
Prof. Ass. Dr. Besmir Sejdiu

Për demonstrim hapni programin nga `5-main`. Regjistroni dy profile të reja, Arta dhe Beni. Përdorni të njëjtin shembull gjatë katër pjesëve që audienca të ndjekë ndryshimin e bilancit.

## 1. Vigan Azemi · Përdoruesit dhe integrimi

Hapni `Data.h`. Një `Profil` mban emrin, bilancin, synimet dhe historikun. Vargu `lista` ka vend për 20 profile. Variabla `sa` tregon sa vende janë përdorur. Për profilin e parë indeksi është 0. Vlera −1 e `aktiv` tregon se askush nuk është kyçur.

Në `User.h`, funksioni `gjej` i kontrollon emrat me radhë. Kur emri gjendet, kthehet indeksi i tij. Regjistrimi e përdor rezultatin për të ndaluar përsëritjen e emrit. Kyçja e përdor për të zgjedhur profilin e duhur.

**Prova.** Regjistroni Artën me PIN provues `0123`. Tentoni përsëri të njëjtin emër. Regjistroni Benin dhe kyçuni si Arta. Shpjegoni pse PIN-i është `string` që të ruhet zeroja e parë.

**Pyetje e mundshme.** Çfarë ndodh pas tri gabimeve? Funksioni `kontrollo` vendos afatin e bllokimit 60 sekonda në të ardhmen. Verifikimi i PIN-it i është lënë bibliotekës së Windows. Në skedar ruhen kripa dhe verifikuesi.

Në `main.cpp`, cikli `do-while` përsërit menynë. Funksioni `vepro` përdor `switch` për të thirrur modulin e zgjedhur. Shkyçja e kthen `aktiv` në −1. `Ruajtja.h` shkruan profilet dhe historikun në disk.

## 2. Alketa Gashi · Bilanci

Në `Account.h`, klasa `Llogaria` e mban indeksin te pjesa `private`. Konstruktori e merr indeksin gjatë krijimit të objektit. Metodat publike `depozito`, `terhiq` dhe `shfaq` punojnë me profilin përkatës. Shënimi `Profil& p` i jep profilit ekzistues emrin e shkurtër `p`. Ndryshimet ruhen drejtpërdrejt te profili.

**Prova.** Depozitoni 100.00 EUR. Tentoni të tërhiqni 101.00 EUR dhe kontrolloni se bilanci mbetet i njëjtë. Tërhiqni 5.50 EUR. Në kujtesë llogaritja është `10000 - 550 = 9450` cent.

**Pyetje e mundshme.** Pse përdorim cent? Çdo cent ruhet si numër i plotë. Në `Data.h`, `neCent` lexon pjesën para dhe pas presjes. Për `5,5` shifra e vetme dhjetore shumëzohet me dhjetë. Funksioni `para` e shfaq rezultatin si 5.50 EUR. Kontrolli para shumëzimit të radhës e mban vlerën brenda kufirit. Edhe 200 veprime me nga 10 000 000 cent japin 2 000 000 000 cent, brenda kufirit të një `int` 32-bitësh.

## 3. Alina Bajrami · Transaksionet

Në `Transaction.h`, funksioni `transfero` kërkon marrësin dhe kontrollon nëse është person tjetër. Verifikon vendin në dy historikët, shumën e lirë dhe kufirin e marrësit. Vetëm pas konfirmimit zbriten centët nga njëra llogari dhe shtohen te tjetra.

**Prova.** Dërgoni 20.00 EUR te Beni. Artës i mbeten 74.50 EUR. Regjistroni 15.00 EUR te Ushqim. Hapni historikun dhe pastaj kërkoni kategorinë Ushqim. Nga katër rreshtat mbetet një.

**Pyetje e mundshme.** Si ruhet rendi i historikut? Kur një rresht nuk plotëson filtrin, `continue` kalon te rreshti pasues. Në vargun `pozita` futen vetëm indekset që përshtaten. Renditja e tyre nuk ndryshon vendin e veprimeve origjinale. Për profilin e parë, ID-ja `1-4` vazhdon të tregojë veprimin e katërt.

## 4. Albiana Bilalli · Raportet dhe kursimet

Në `Report.h`, funksioni `raporti` numëron veprimet e periudhës. Për të hyrat mbledh depozitat dhe transferimet hyrëse. Vetëm shpenzimet e kategorizuara hyjnë në llogaritjen e minimumit, maksimumit dhe mesatares.

**Prova.** Vendosni synimin e bilancit 100.00 EUR. Artës i kanë mbetur 59.50 EUR, prandaj `100.0 * 5950 / 10000` jep 59.50%. Tani hapni raportin. Me një shpenzim të vetëm, minimumi, maksimumi dhe mesatarja janë nga 15.00 EUR.

Për të treguar renditjen, hapni programin individual të raporteve. Ai fillon me shpenzimet 15.00 dhe 5.00 EUR. Cikli i parë zgjedh një pozicion. Cikli i dytë kërkon një vlerë më të vogël pas tij dhe i ndërron vendet me një variabël të përkohshme. Rezultati është 5.00, 15.00 dhe mesatarja është 10.00 EUR. Kur nuk ka shpenzime, programi kthehet para pjesëtimit.

**Pyetje e mundshme.** Ku përdoret matrica? Te `krahaso`, çdo rresht i `tabela` përfaqëson një muaj. Tri kolonat ruajnë hyrjet, shpenzimet dhe kursimet neto. Për shembull, `tabela[1][1]` tregon shpenzimet e muajit të kaluar. Grafiku përdor të njëjtën shkallë për të gjithë muajt.

## Mbyllja e prezantimit

Kthehuni te programi i bashkuar. Shkyçni Artën dhe hyni si Beni. Tregoni rreshtin **Pranuar** dhe bilancin **20.00 EUR**. Mbylleni dhe rihapeni programin nga e njëjta dosje. Kjo provë lidh kyçjen, llogarinë, historikun dhe ruajtjen lokale në një shembull.
