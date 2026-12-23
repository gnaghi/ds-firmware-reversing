param([string]$Image, [string]$Nds = "", [string]$Gba = "", [string]$Boot = "always")
# Copies $Image to firmware_test.bin, restarts the melonDS test instance and boots the firmware.
# With -Nds: the ROM is started at once (-Boot always); DirectBoot in melonDS.toml decides whether
# it goes through the firmware menu (false) or is booted directly (true, set 2026-10-10 for fw/ tests).
$dir = 'E:\Alex\emu\NDS\melonDS_test'
$s = Split-Path -Parent $MyInvocation.MyCommand.Path
Get-Process melonDS -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '*melonDS_test*' } | Stop-Process -Force
Start-Sleep -Milliseconds 800
Copy-Item -Force $Image "$dir\firmware_test.bin"
$args = @()
# ROM paths are quoted: they may hold spaces
if ($Nds -ne "") { $args += '-b', $Boot, "`"$Nds`""; if ($Gba -ne "") { $args += "`"$Gba`"" } }
if ($args.Count -gt 0) { Start-Process -FilePath "$dir\melonDS.exe" -ArgumentList $args -WorkingDirectory $dir }
else {
  Start-Process -FilePath "$dir\melonDS.exe" -WorkingDirectory $dir
  Start-Sleep -Seconds 3
  & "$s\menu.ps1" -Top 'File' -Item 'Boot firmware' | Out-Null
  Start-Sleep -Milliseconds 800
  & "$s\keys.ps1" -Keys '{ESC}' -WaitMs 300   # closes the File popup left open by UI Automation
}
Write-Output "booted $Image"
