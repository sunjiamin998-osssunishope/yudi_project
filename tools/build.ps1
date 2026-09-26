$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

if (-not (Get-Command sdcc -ErrorAction SilentlyContinue)) {
    Write-Host ""
    Write-Host "ERROR: sdcc was not found in PATH." -ForegroundColor Red
    Write-Host "Install SDCC, reopen VS Code, then run this task again."
    exit 1
}

$build = Join-Path $root "build"
if (Test-Path $build) {
    Remove-Item $build -Recurse -Force
}
New-Item -ItemType Directory -Path $build | Out-Null

$sources = @(
    "delay",
    "rain",
    "key",
    "motor",
    "led",
    "lcd1602",
    "uart",
    "main"
)

foreach ($name in $sources) {
    Write-Host "Compiling $name.c ..."
    & sdcc -mmcs51 --model-small --std-sdcc11 --opt-code-size `
        -I"$root\include" `
        -c "$root\src\$name.c" `
        -o "$build\$name.rel"

    if ($LASTEXITCODE -ne 0) {
        throw "Compile failed: $name.c"
    }
}

$rels = $sources | ForEach-Object { "$build\$_.rel" }

Write-Host "Linking ..."
& sdcc -mmcs51 --model-small --out-fmt-ihx `
    $rels `
    -o "$build\smart_clothes.ihx"

if ($LASTEXITCODE -ne 0) {
    throw "Link failed."
}

Copy-Item "$build\smart_clothes.ihx" "$build\smart_clothes.hex"

Write-Host ""
Write-Host "BUILD SUCCESS" -ForegroundColor Green
Write-Host "Firmware:"
Write-Host "  $build\smart_clothes.hex"
Write-Host ""
Write-Host "Open STC-ISP, select STC89C52RC, load this HEX and download."
