param([switch]$UseBuiltExe)
$ErrorActionPreference = 'Stop'
if (-not $UseBuiltExe) { & (Join-Path $PSScriptRoot 'build.ps1') }
$name = 'LockIndicator-v1.3.0-win-x64'
$dist = Join-Path $PSScriptRoot 'dist'
$dest = Join-Path $dist $name
New-Item -ItemType Directory -Path $dest -Force | Out-Null
$inputs = @('artifacts\LockIndicator.exe', 'LICENSE', 'THIRD-PARTY-NOTICES.md','docs\README.txt')
foreach ($inputFile in $inputs) {
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $inputFile) -Destination $dest -Force
}
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zipPath = Join-Path $dist "$name.zip"
$stream = [System.IO.File]::Create($zipPath)
try {
    $archive = [System.IO.Compression.ZipArchive]::new($stream, [System.IO.Compression.ZipArchiveMode]::Create)
    try {
        foreach ($inputFile in $inputs) {
            $leaf = Split-Path $inputFile -Leaf
            [System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                $archive, (Join-Path $dest $leaf), "$name/$leaf",
                [System.IO.Compression.CompressionLevel]::Optimal) | Out-Null
        }
    } finally { $archive.Dispose() }
} finally { $stream.Dispose() }
Get-FileHash -LiteralPath (Join-Path $dest 'LockIndicator.exe'), $zipPath -Algorithm SHA256
