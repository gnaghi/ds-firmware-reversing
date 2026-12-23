param([string]$Buttons = "A", [int]$HoldMs = 250, [int]$AfterMs = 300)
# Holds DS buttons in the melonDS test instance (key bindings of its melonDS.toml, given as
# scancodes). Several buttons: "A+B". Sends virtual key + scancode.
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class K {
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
  [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint type);
}
"@
$map = @{ A = 32; B = 31; X = 17; Y = 30; L = 86; R = 54; START = 28; SELECT = 57; UP = 328; DOWN = 336; LEFT = 331; RIGHT = 333; LID = 13 }
$ext = @{ 328 = 0x26; 336 = 0x28; 331 = 0x25; 333 = 0x27 }
$p = Get-Process melonDS -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '*melonDS_test*' } | Select-Object -First 1
if (-not $p) { Write-Output "no test instance"; exit 1 }
$h = $p.MainWindowHandle
[K]::ShowWindow($h, 9) | Out-Null
[K]::SetForegroundWindow($h) | Out-Null
Start-Sleep -Milliseconds 150
if ([K]::GetForegroundWindow() -ne $h) { Write-Output "warning: melonDS is not in the foreground" }
$keys = @()
foreach ($b in $Buttons.ToUpper().Split('+')) {
  $c = $map[$b]
  if ($c -ge 256) { $keys += ,@($ext[$c], ($c -band 0xFF), 1) }
  else { $keys += ,@([K]::MapVirtualKey([uint32]$c, 3), $c, 0) }
}
foreach ($k in $keys) { [K]::keybd_event(0, [byte]$k[1], [uint32]($k[2] -bor 8), [UIntPtr]::Zero) }
Start-Sleep -Milliseconds $HoldMs
foreach ($k in $keys) { [K]::keybd_event(0, [byte]$k[1], [uint32]($k[2] -bor 10), [UIntPtr]::Zero) }
Start-Sleep -Milliseconds $AfterMs
