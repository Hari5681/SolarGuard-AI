# SolarGuard project setup / maintenance. Windows PowerShell 5.1+, no admin.
# From extracted project: .\Setup_Project.ps1 -Action Verify
# Backup: .\Setup_Project.ps1 -Action Backup
# Extract original ZIP to a NEW directory:
# .\Setup_Project.ps1 -Action Extract -ZipPath C:\path\SolarGuard_AI_FYP.zip -Destination C:\path\new-project-parent
param(
  [ValidateSet("Initialize","Verify","Backup","Extract","Log")][string]$Action="Initialize",
  [string]$ZipPath, [string]$Destination, [string]$Note
)
$ErrorActionPreference="Stop"
$root=$PSScriptRoot
$dirs=@("00_Project_Master","01_Research_Papers","02_Hardware","03_ESP32_Firmware","04_AI_Machine_Learning","05_Datasets\raw","05_Datasets\processed","06_IoT_Dashboard","07_Testing_Results","08_Documentation","09_Project_Updates")
try {
 switch($Action){
  "Extract" {
    if(!$ZipPath -or !$Destination){throw "Provide -ZipPath and a new -Destination directory."}
    if(!(Test-Path -LiteralPath $ZipPath -PathType Leaf)){throw "ZIP not found."}
    if(Test-Path -LiteralPath $Destination){throw "Destination already exists. Refusing to overwrite."}
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $dest=[IO.Path]::GetFullPath($Destination)
    $prefix=$dest.TrimEnd([IO.Path]::DirectorySeparatorChar)+[IO.Path]::DirectorySeparatorChar
    $archive=[IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath $ZipPath).Path)
    try {
      foreach($entry in $archive.Entries){
        $full=[IO.Path]::GetFullPath([IO.Path]::Combine($dest,$entry.FullName))
        if(!$full.StartsWith($prefix,[StringComparison]::OrdinalIgnoreCase)){throw "Unsafe archived entry."}
      }
    } finally {$archive.Dispose()}
    Expand-Archive -LiteralPath $ZipPath -DestinationPath $dest
    Write-Host "Extracted to $dest. Open SolarGuard_AI_FYP."
  }
  "Initialize" {
    foreach($dir in $dirs){$null=New-Item -ItemType Directory -Force -Path (Join-Path $root $dir)}
    Write-Host "Project directories ready. No existing files replaced."
  }
  "Verify" {
    foreach($dir in $dirs){if(!(Test-Path -LiteralPath (Join-Path $root $dir) -PathType Container)){throw "Missing directory $dir"}}
    foreach($file in @("README.md","AI_HANDOVER.md","02_Hardware\pin_map.csv","09_Project_Updates\CHANGELOG.md")){
      if(!(Test-Path -LiteralPath (Join-Path $root $file) -PathType Leaf)){throw "Missing file $file"}
    }
    Write-Host "Required structure present. This does not verify hardware or accuracy."
  }
  "Backup" {
    $stamp=Get-Date -Format 'yyyyMMdd-HHmmss'
    $parent=Split-Path -Parent $root
    $dest=Join-Path $parent ("SolarGuard_backup_"+$stamp)
    if(Test-Path -LiteralPath $dest){throw "Backup destination exists."}
    Copy-Item -LiteralPath $root -Destination $dest -Recurse
    Write-Host "Backup saved at $dest"
  }
  "Log" {
    if([string]::IsNullOrWhiteSpace($Note)){throw "Provide -Note with the update summary."}
    $date=Get-Date -Format 'yyyy-MM-dd HH:mm:ss zzz'
    Add-Content -LiteralPath (Join-Path $root "09_Project_Updates\CHANGELOG.md") -Encoding UTF8 -Value ("`r`n## "+$date+"`r`n- "+$Note)
    Write-Host "Update appended. Review AI_HANDOVER.md and master if facts changed."
  }
 }
} catch {Write-Error $_;exit 1}
