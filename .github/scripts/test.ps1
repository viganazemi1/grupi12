param([string]$Repository = "$PSScriptRoot/../..")
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path $Repository).Path
$build = Join-Path ([IO.Path]::GetTempPath()) ("smartmoney-ci-" + [guid]::NewGuid())
[IO.Directory]::CreateDirectory($build) | Out-Null
$flags = '-std=c++17','-Wall','-Wextra','-Wpedantic','-Werror'
function Build-Program($source, $name) {
    & g++ @flags $source -o (Join-Path $build "$name.exe") -lbcrypt
    if ($LASTEXITCODE -ne 0) { throw "Deshtoi kompajlimi: $source" }
}

Push-Location $build
try {
    $modules = [ordered]@{user='User'; account='Account'; transactions='Transaction'; reports='Report'}
    $final = Test-Path "$root/main.cpp"
    # Nje dege e njohur duhet te kete testin e vet edhe kur permban module te tjera.
    $branch = if ($env:GITHUB_HEAD_REF) { $env:GITHUB_HEAD_REF } else { $env:GITHUB_REF_NAME }
    if ($branch -match '^feature-(user|account|transactions|reports)$') {
        $required = $Matches[1]
        if (!(Test-Path "$root/tests/$required.cpp")) { throw "Mungon testi i deges: $required" }
    }
    $count = 0
    foreach ($name in $modules.Keys) {
        $source = Join-Path $root "tests/$name.cpp"
        $header = Join-Path $root ($modules[$name] + '.h')
        if (!$final -and !(Test-Path $header) -and !(Test-Path $source)) { continue }
        if (!(Test-Path $source) -or !(Test-Path $header)) { throw "Modul i paplote: $name" }
        Build-Program $source $name
        & (Join-Path $build "$name.exe")
        if ($LASTEXITCODE -ne 0) { throw "Deshtoi testi: $name" }
        Write-Output "PASS $name"
        $count++
    }
    if (!$count) { throw 'Nuk u gjet asnje test moduli.' }
    if ($final) {
        Build-Program "$root/main.cpp" 'SmartMoney'
        $output = '0' | & (Join-Path $build 'SmartMoney.exe')
        if ($LASTEXITCODE -ne 0 -or ($output -join ' ') -notmatch 'SMARTMONEY') {
            throw 'Deshtoi prova e nisjes dhe daljes nga programi.'
        }
        Write-Output 'PASS main.cpp'
    }
    $summary = "C++17: $count teste moduli kaluan. Programi i integruar i pranishem: $final."
    Write-Output $summary
    if ($env:GITHUB_STEP_SUMMARY) { Add-Content $env:GITHUB_STEP_SUMMARY $summary }
} finally {
    Pop-Location
    # Dosja unike e perkohshme permban vetem daljen e ketij ekzekutimi.
    if ([IO.Path]::GetDirectoryName($build) -eq [IO.Path]::GetTempPath().TrimEnd('\','/') -and
        [IO.Path]::GetFileName($build) -match '^smartmoney-ci-[a-f0-9-]{36}$') {
        Remove-Item -LiteralPath $build -Recurse -Force
    }
}
