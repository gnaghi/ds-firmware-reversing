param([string]$Top = "File", [string]$Item = "")
# Lists or invokes a menu item of the melonDS test instance through UI Automation.
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
$A = [System.Windows.Automation.AutomationElement]
$T = [System.Windows.Automation.TreeScope]
$p = Get-Process melonDS -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '*melonDS_test*' } | Select-Object -First 1
if (-not $p) { Write-Output "no test instance"; exit 1 }
$pidCond = New-Object System.Windows.Automation.PropertyCondition($A::ProcessIdProperty, $p.Id)
$miCond = New-Object System.Windows.Automation.PropertyCondition($A::ControlTypeProperty, [System.Windows.Automation.ControlType]::MenuItem)
$both = New-Object System.Windows.Automation.AndCondition($pidCond, $miCond)
function Find-Items { $c = $A::RootElement.FindAll($T::Descendants, $both); $r = @(); for ($i = 0; $i -lt $c.Count; $i++) { $r += ,$c.Item($i) }; return ,$r }
$topEl = $null
foreach ($e in (Find-Items)) { if ($e.Current.Name -eq $Top) { $topEl = $e; break } }
if ($null -eq $topEl) { Write-Output "menu '$Top' not found"; exit 1 }
$ec = $topEl.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
$ec.Expand(); Start-Sleep -Milliseconds 500
$items = Find-Items
if ($Item -eq "") { foreach ($e in $items) { Write-Output $e.Current.Name }; $ec.Collapse(); exit 0 }
foreach ($e in $items) {
  if ($e.Current.Name -like "$Item*") {
    $e.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern).Invoke()
    Write-Output "invoked $($e.Current.Name)"; exit 0
  }
}
Write-Output "item '$Item' not found"; $ec.Collapse(); exit 1
