$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'src\LockIndicator\LockIndicator.csproj'
$output = Join-Path $PSScriptRoot 'dist\win-x64'
dotnet publish $project -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -p:EnableCompressionInSingleFile=true -p:PublishReadyToRun=false -p:IncludeNativeLibrariesForSelfExtract=true -p:PublishTrimmed=false -p:DebugType=None -p:DebugSymbols=false -p:CopyOutputSymbolsToPublishDirectory=false -o $output --nologo
if ($LASTEXITCODE -ne 0) { throw 'Publish failed.' }
Copy-Item (Join-Path $PSScriptRoot 'LICENSE') $output -Force
Copy-Item (Join-Path $PSScriptRoot 'THIRD-PARTY-NOTICES.md') $output -Force
Copy-Item (Join-Path $PSScriptRoot 'licenses') $output -Recurse -Force
Write-Host "Published to $output"
