param([int]$X, [int]$Y, [int]$HoldMs = 150, [int]$AfterMs = 300)
# Taps the melonDS test window at (X, Y) given in screenshot pixels (shot.ps1 output, which is
# rendered at 100 % while the window is DPI-scaled). Moves the real mouse cursor.
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class M {
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint f, int x, int y, uint d, UIntPtr e);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr h);
}
"@
[M]::SetProcessDPIAware() | Out-Null
$p = Get-Process melonDS -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '*melonDS_test*' } | Select-Object -First 1
if (-not $p) { Write-Output "no test instance"; exit 1 }
$h = $p.MainWindowHandle
[M]::SetForegroundWindow($h) | Out-Null
$r = New-Object M+RECT
[M]::GetWindowRect($h, [ref]$r) | Out-Null
$scale = ($r.R - $r.L) / 272.0   # screenshot width is 272 px at 100 %
$sx = $r.L + [int]($X * $scale); $sy = $r.T + [int]($Y * $scale)
[M]::SetCursorPos($sx, $sy) | Out-Null
Start-Sleep -Milliseconds 80
[M]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero)
Start-Sleep -Milliseconds $HoldMs
[M]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero)
Start-Sleep -Milliseconds $AfterMs
Write-Output "tap at screen $sx,$sy (scale $scale)"
