$ErrorActionPreference='Stop'
$rate=48000
function New-Chime([double]$frequency) {
    $duration=0.32
    $count=[int]($rate*$duration)
    $samples=[short[]]::new($count)
    for($i=0;$i -lt $count;$i++) {
        $t=$i/[double]$rate
        $attack=[Math]::Sin([Math]::Min(1,$t/0.0025)*[Math]::PI/2)
        $tail=[Math]::Pow([Math]::Sin([Math]::Min(1,($duration-$t)/0.065)*[Math]::PI/2),2)
        $p=2*[Math]::PI*$frequency*$t
        # A single struck pitch with quiet, faster-decaying metallic partials.
        $body=[Math]::Sin($p)*[Math]::Exp(-13*$t)
        $metal=0.15*[Math]::Sin(2.76*$p)*[Math]::Exp(-25*$t)+0.045*[Math]::Sin(4.07*$p)*[Math]::Exp(-42*$t)
        $samples[$i]=[short][Math]::Round(32767*0.17*$attack*$tail*($body+$metal)/1.195)
    }
    return ,$samples
}
function Write-Wav([string]$path,[short[]]$samples) {
    $writer=[IO.BinaryWriter]::new([IO.File]::Create($path))
    try {
        $writer.Write([Text.Encoding]::ASCII.GetBytes('RIFF'));$writer.Write([int](36+$samples.Length*2))
        $writer.Write([Text.Encoding]::ASCII.GetBytes('WAVEfmt '));$writer.Write([int]16)
        $writer.Write([short]1);$writer.Write([short]1);$writer.Write([int]$rate);$writer.Write([int]($rate*2));$writer.Write([short]2);$writer.Write([short]16)
        $writer.Write([Text.Encoding]::ASCII.GetBytes('data'));$writer.Write([int]($samples.Length*2))
        foreach($sample in $samples){$writer.Write([short]$sample)}
    } finally {$writer.Dispose()}
}
$on=New-Chime 1046.50
$off=New-Chime 783.99
Write-Wav (Join-Path $PSScriptRoot 'SoftChime-ON.wav') $on
Write-Wav (Join-Path $PSScriptRoot 'SoftChime-OFF.wav') $off
