param([switch]$RunAfterBuild)

$ErrorActionPreference = "Stop"

$workspaceRoot = Split-Path -Parent $PSScriptRoot
$simulationsRoot = Join-Path $workspaceRoot "simulations"
$compiler = "C:\msys64\ucrt64\bin\g++.exe"

if (-not (Test-Path $simulationsRoot)) {
    Write-Host "Simulations directory not found."
    exit 1
}

$simulations = @(Get-ChildItem $simulationsRoot -Directory | Sort-Object Name)

if ($simulations.Count -eq 0) {
    Write-Host "No simulations found."
    exit 1
}

Write-Host "`nAvailable simulations:"

for ($i = 0; $i -lt $simulations.Count; $i++) {
    Write-Host "$($i + 1). $($simulations[$i].Name)"
}

do {
    $selection = 0
    $choice = Read-Host "`nSelect a simulation"

    $valid = [int]::TryParse($choice, [ref]$selection) `
        -and $selection -ge 1 `
        -and $selection -le $simulations.Count

    if (-not $valid) {
        Write-Host "Invalid selection. Try again."
    }
} until ($valid)

$simulation = $simulations[$selection - 1]
$sourceRoot = Join-Path $simulation.FullName "src"

if (-not (Test-Path $sourceRoot)) {
    Write-Host "This simulation has no src directory."
    exit 1
}

$sourceFiles = @(
    Get-ChildItem $sourceRoot -Filter "*.cpp" -File -Recurse |
    Sort-Object FullName
)

if ($sourceFiles.Count -eq 0) {
    Write-Host "No C++ source files found."
    exit 1
}

$includeDirs = @($sourceRoot)

$includeDirs += Get-ChildItem $sourceRoot -Directory -Recurse |
    ForEach-Object { $_.FullName }

$includeDirs = $includeDirs | Select-Object -Unique

$output = Join-Path $sourceRoot "main.exe"

$compilerArgs = @(
    "-std=c++20",
    "-Wall",
    "-Wextra"
)

foreach ($file in $sourceFiles) {
    $compilerArgs += $file.FullName
}

$compilerArgs += @("-o", $output)

foreach ($directory in $includeDirs) {
    $compilerArgs += "-I$directory"
}

$compilerArgs += @(
    "-IC:/msys64/ucrt64/include",
    "-LC:/msys64/ucrt64/lib",
    "-lraylib",
    "-lopengl32",
    "-lgdi32",
    "-lwinmm"
)

Write-Host "`nBuilding $($simulation.Name)..."

& $compiler @compilerArgs

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed."
    exit $LASTEXITCODE
}

Write-Host "`nBuild successful."

if ($RunAfterBuild) {
    Write-Host "`nRunning $($simulation.Name)..."

    & $output

    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}