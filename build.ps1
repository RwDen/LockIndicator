$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'src\LockIndicator\LockIndicator.csproj'
dotnet build $project -c Release --nologo
if ($LASTEXITCODE -ne 0) { throw 'Release build failed.' }
