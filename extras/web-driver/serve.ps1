# Serves the URX Core75 Web Driver on http://localhost:5173
# WebHID requires a secure context, so open it via localhost (not file://).
param([int]$Port = 5173)

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Write-Host "URX Core75 Web Driver" -ForegroundColor Magenta
Write-Host "Serving $root"
Write-Host "Open http://localhost:$Port in Chrome or Edge" -ForegroundColor Cyan

# Prefer Python; fall back to a tiny .NET listener if Python is missing.
if (Get-Command python -ErrorAction SilentlyContinue) {
    Push-Location $root
    try { python -m http.server $Port } finally { Pop-Location }
} elseif (Get-Command py -ErrorAction SilentlyContinue) {
    Push-Location $root
    try { py -m http.server $Port } finally { Pop-Location }
} else {
    Write-Host "Python not found. Start any static server in this folder, e.g. 'npx serve'." -ForegroundColor Yellow
}
