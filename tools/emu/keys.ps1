param([string]$Keys, [int]$WaitMs = 300)
# Focuses the melonDS test instance and sends keys with SendKeys syntax (e.g. "%f", "{DOWN}", "{ENTER}").
Add-Type -AssemblyName System.Windows.Forms
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class F { [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h); }
"@
$p = Get-Process melonDS -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '*melonDS_test*' } | Select-Object -First 1
if (-not $p) { Write-Output "no test instance"; exit 1 }
[F]::SetForegroundWindow($p.MainWindowHandle) | Out-Null
Start-Sleep -Milliseconds 200
[System.Windows.Forms.SendKeys]::SendWait($Keys)
Start-Sleep -Milliseconds $WaitMs
