# Arkitektura

SmartMoney është aplikacion lokal për Windows me një pikë hyrjeje në main.cpp. Menyja lexon tekstin, kontrollon formatin e shumës dhe ia kalon vlerën në cent modulit të zgjedhur.

| Shtresa | Skedarët | Shembull |
|---|---|---|
| Ndërfaqja | main.cpp, Meny.h, Terminal.h | Zgjedh marrësin, shfaq shumën dhe kërkon konfirmim. |
| Logjika | User.h, Account.h, Transaction.h, Report.h | Transferimi kontrollon të dy profilet përpara ndryshimit të bilanceve. |
| Modeli | Data.h | Profil, Levizje, Buxhet dhe Synim janë të përbashkëta mes moduleve. |
| Ruajtja | Storage.h | Publikon kopjen e plotë të të dhënave pasi shkruhen përdoruesit, lëvizjet dhe synimet. |
| Demonstrimi | Demo.h | Krijon të dhëna fiktive duke thirrur metodat e moduleve në dosjen data-demo. |

Pas një transferimi të konfirmuar, dërguesi dhe marrësi marrin secili nga një lëvizje në historik. Raporti lexon historikun pa ndryshuar renditjen e tij. Rezervimi për një synim zvogëlon bilancin e lirë dhe rrit shumën e rezervuar. Katër testet kanë secili main() të vet dhe ndërtohen veçmas.
