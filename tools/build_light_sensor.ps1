$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$sdccCommand = Get-Command sdcc -ErrorAction SilentlyContinue
if ($sdccCommand) {
    $sdcc = $sdccCommand.Source
} else {
    $sdcc = "D:\Program Files\SDCC\bin\sdcc.exe"
}

if (-not (Test-Path -LiteralPath $sdcc)) {
    throw "SDCC was not found. Install SDCC or add sdcc.exe to PATH."
}

$source = Join-Path $root "examples\light_sensor\light_sensor.c"
$delaySource = Join-Path $root "src\delay.c"
$uartSource = Join-Path $root "src\uart.c"
$include = Join-Path $root "include"
$build = Join-Path $root "build\light_sensor"
$sdccBin = Split-Path -Parent $sdcc
New-Item -ItemType Directory -Path $build -Force | Out-Null
Get-ChildItem -LiteralPath $build -File -ErrorAction SilentlyContinue | Remove-Item -Force

Write-Host "Using SDCC: $sdcc"
$cc1Shim = Join-Path $build "cc1.exe"
$needsCc1Shim = (Test-Path -LiteralPath (Join-Path $sdccBin "cc1")) -and
    -not (Test-Path -LiteralPath (Join-Path $sdccBin "cc1.exe"))
if ($needsCc1Shim) {
    # This SDCC package ships its GCC front end as extensionless "cc1";
    # sdcpp on Windows looks for cc1.exe on PATH. Copy it locally for this build.
    Copy-Item -LiteralPath (Join-Path $sdccBin "cc1") -Destination $cc1Shim -Force
    $env:PATH = "$build;$sdccBin;$env:PATH"
}

try {
    $compileUnits = @(
        @{ Name = "light_sensor"; Source = $source },
        @{ Name = "delay"; Source = $delaySource },
        @{ Name = "uart"; Source = $uartSource }
    )

    foreach ($unit in $compileUnits) {
        Write-Host "Compiling $($unit.Name).c ..."
        & $sdcc -mmcs51 --model-small --std-sdcc11 --opt-code-size `
            "-I$include" -c $unit.Source `
            -o (Join-Path $build "$($unit.Name).rel")
        if ($LASTEXITCODE -ne 0) {
            throw "Compile failed: $($unit.Name).c"
        }
    }

    $rels = $compileUnits | ForEach-Object { Join-Path $build "$($_.Name).rel" }
    Write-Host "Linking ..."
    & $sdcc -mmcs51 --model-small --out-fmt-ihx $rels `
        -o (Join-Path $build "light_sensor.ihx")
    $sdccExitCode = $LASTEXITCODE
} finally {
    if ($needsCc1Shim -and (Test-Path -LiteralPath $cc1Shim)) {
        Remove-Item -LiteralPath $cc1Shim -Force
    }
}

if ($sdccExitCode -ne 0) {
    throw "SDCC compilation/link failed."
}

$ihx = Join-Path $build "light_sensor.ihx"
$hex = Join-Path $build "light_sensor.hex"
if (-not (Test-Path -LiteralPath $ihx)) {
    throw "SDCC did not produce light_sensor.ihx."
}
Copy-Item -LiteralPath $ihx -Destination $hex -Force

Write-Host "BUILD SUCCESS" -ForegroundColor Green
Write-Host "Firmware: $hex"
