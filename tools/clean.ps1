$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$build = Join-Path $root "build"

if (Test-Path $build) {
    Remove-Item $build -Recurse -Force
    Write-Host "Build directory removed."
} else {
    Write-Host "Nothing to clean."
}
