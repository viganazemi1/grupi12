# Kontributet në SmartMoney

Kopjoni URL-në nga **Code → HTTPS** në repository-n e grupit. Në PowerShell, nga dosja ku dëshironi klonin:

```powershell
$url = Read-Host "URL e repository-t te grupit"
git clone $url SmartMoney
cd SmartMoney
git remote -v
git fetch origin
git branch -a
code .
```

Zgjidhni degën tuaj me `git switch EMRI`. Nëse dega është e re dhe mungon edhe te origin, krijojeni me `git switch -c EMRI origin/main`. Kontrolloni `git status -sb` përpara përditësimit. Kur dosja është e pastër, përdorni `git pull --ff-only` në degën që ndjek origin, pastaj `git fetch origin` dhe `git merge origin/main` për të marrë bazën më të fundit. Në paketën lokale historike, origin mund të jetë një bundle. Për publikim punoni në klonin e URL-së së verifikuar.

## Komandat sipas anëtarit

Ekzekutoni vetëm bllokun tuaj. Bëni commit kur diff-i përmban ndryshimin real që përshkruan mesazhi. Përdorni `git add -p` për të zgjedhur veçmas ndryshimet funksionale dhe testet. Kur ndryshon Data.h, rishikojeni bashkë dhe përfshijeni aty ku prezantohet kontrata e re.

### Vigan · feature-user

```powershell
git switch feature-user
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/user.cpp -o user.exe -lbcrypt
.\user.exe
git add -p User.h tests/user.cpp
git diff --cached
git commit -m "feat: validate profile registration and login"
git push -u origin feature-user
```

### Alina · feature-account

```powershell
git switch feature-account
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/account.cpp -o account.exe
.\account.exe
git add -p Account.h tests/account.cpp
git diff --cached
git commit -m "feat: enforce balance and card limits"
git push -u origin feature-account
```

### Alketa · feature-transactions

```powershell
git switch feature-transactions
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/transactions.cpp -o transactions.exe
.\transactions.exe
git add -p Transaction.h tests/transactions.cpp
git diff --cached
git commit -m "feat: filter transaction history and export receipts"
git push -u origin feature-transactions
```

### Albiana · feature-reports

```powershell
git switch feature-reports
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/reports.cpp -o reports.exe
.\reports.exe
git add -p Report.h tests/reports.cpp
git diff --cached
git commit -m "feat: calculate monthly reports and savings progress"
git push -u origin feature-reports
```

## Review, konfliktet dhe sinkronizimi

1. Hapni **Pull requests → New pull request**. Zgjidhni bazën main, degën personale dhe reviewer-in sipas [roleve](docs/TeamRoles.md). Plotësoni template-in me issue-n, skedarët, komandat dhe rezultatin e testimit.
2. Reviewer-i lexon diff-in, kontrollon kontratën Data.h, ekzekuton testin dhe dokumenton gjetjet në **Review changes**. Autori adreson komentet me commit dhe push në të njëjtën degë.
3. Kur `git merge origin/main` në degën personale raporton konflikt, lexoni `git status`, hapni skedarët në VS Code dhe bashkoni sjelljen e kërkuar. Kontrolloni diff-in, ekzekutoni testet, përdorni `git add SKEDARI`, pastaj `git merge --continue`. Për të anuluar një bashkim lokal të papërfunduar përdorni `git merge --abort`.
4. Pas review-t real, CI dhe autorizimit të liderit, bashkimi bëhet në GitHub. Në klonin tuaj përditësoni bazën me `git switch main` dhe `git pull --ff-only origin main`. Kthehuni në degën tuaj dhe merrni bazën e re me `git merge origin/main`. Përpara push-it kontrolloni `git status -sb` dhe `git log --oneline -5`.

Conventional Commits përfshin feat, fix, docs, test, refactor, style, chore dhe ci. Përdorni një qëllim për commit dhe mbani identitetin personal të konfiguruar në Git.
