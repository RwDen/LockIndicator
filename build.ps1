param([switch]$Test)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    if ($Test) {
        & .\build.cmd test
        if ($LASTEXITCODE -ne 0) { throw 'Test build failed.' }
        & .\artifacts\regression.exe
        if ($LASTEXITCODE -ne 0) { throw 'Regression check failed.' }
    } else {
        & .\build.cmd
        if ($LASTEXITCODE -ne 0) { throw 'Release build failed.' }
    }
} finally {
    Pop-Location
}
