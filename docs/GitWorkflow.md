# Rrjedha e degëve dhe Pull Requests

Nga baza e përbashkët në main, secili punon në degën e vet dhe hap një PR për ndryshimet e testuara. Numrat më poshtë shënojnë rendin e planifikimit. GitHub cakton numrat realë kur krijohen PR-të.

| Radha | Dega → main | Titulli i planifikuar | Reviewer |
|---|---|---|---|
| 1 | feature-user | Implement user authentication and profiles | Albiana |
| 2 | feature-account | Implement account and balance management | Vigan |
| 3 | feature-transactions | Implement transaction management system | Alina |
| 4 | feature-reports | Implement financial reports and statistics | Alketa |
| 5 | feature-user, pas bashkimit të moduleve | Integrate SmartMoney modules and dashboard | Albiana |

Për çdo issue shëno përgjegjësin, degën, kriteret dhe checklistën. Përdor etiketat **enhancement**, **bug**, **documentation**, **testing**, **user**, **account**, **transactions**, **reports** dhe **high priority** sipas natyrës dhe urgjencës reale. Në Project Board, një issue kalon nga **To Do** në **In Progress** kur nis puna, në **In Review** kur hapet PR-ja dhe në **Done** pasi verifikohet rezultati.

## Detyrat që mbeten për grupin

| Titulli i issue-s së propozuar | Përgjegjësi / dega | Kriteret dhe provat |
|---|---|---|
| Verifiko integrimin dhe aksesin e ekipit | Vigan / feature-user | Kontrollo URL-në, default branch, akseset dhe historikun e largët. Krahaso me bazën lokale. Ekzekuto CI nga një klon i pastër. |
| Verifiko kufirin ditor të kartelës pas rinisjes | Alina / feature-account | Provo pagesë deri te kufiri, rinis programin, provo tejkalim dhe bashkëngjit rezultatet në PR. |
| Verifiko faturën e transferimit nga të dy profilet | Alketa / feature-transactions | Krahaso shumën, palët dhe të dy historikët pas transferimit. Eksporto faturën dhe kontrolloje kundrejt historikut. |
| Verifiko raportin në kalimin dhjetor–janar | Albiana / feature-reports | Provo me lëvizje në të dy muajt. Kontrollo totalet mujore, përqindjet dhe periudhën pa transaksione. |

## Dorëzimi

1. Secili përgjegjës kontrollon diff-in dhe hap PR nga llogaria e tij. Reviewer-i jep review të dokumentuar. Çdo korrigjim ruhet me commit të ri.
2. Pas miratimit të reviewer-it dhe autorizimit të liderit, bashkoni modulet dhe më pas integrimin. Shënoni numrat dhe URL-të reale.
3. Nga një klon i freskët i main, ekzekutoni testet, nisni demonstrimin dhe kontrolloni që Actions ka përfunduar për SHA-në e dorëzimit.
4. Dorëzoni URL-në e repository-t, SHA-në e main, lidhjet e PR-ve, review-ve dhe ekzekutimit të CI. Verifikoni që profesori ka qasje.
