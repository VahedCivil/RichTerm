$ErrorActionPreference = 'Stop'
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$nuget = Get-Command nuget -ErrorAction SilentlyContinue
if (-not $nuget) {
    throw 'NuGet CLI was not found. Install nuget.exe and ensure it is on PATH.'
}
$outDir = Join-Path $scriptDir 'artifacts'
New-Item -ItemType Directory -Force -Path $outDir | Out-Null
Push-Location $scriptDir
try {
    & nuget pack (Join-Path $scriptDir 'RichTerm.nuspec') -OutputDirectory $outDir
    if ($LASTEXITCODE -ne 0) { throw "nuget pack failed with exit code $LASTEXITCODE" }
}
finally {
    Pop-Location
}
