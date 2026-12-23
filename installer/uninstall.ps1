# Removes the Apswa keyboard and the Abkhaz language added by install.ps1.
$ErrorActionPreference = 'Stop'

$dll = 'kbdapswa.dll'
$root = 'HKLM:\SYSTEM\CurrentControlSet\Control\Keyboard Layouts'
$own = @(Get-ChildItem $root | Where-Object { $_.GetValue('Layout File') -eq $dll })
$klids = $own | ForEach-Object { $_.PSChildName }

$list = Get-WinUserLanguageList
foreach ($lang in @($list | Where-Object { $_.LanguageTag -like 'ab*' })) {
    foreach ($tip in @($lang.InputMethodTips)) {
        if ($klids -contains $tip.Split(':')[1]) { [void]$lang.InputMethodTips.Remove($tip) }
    }
    if ($lang.InputMethodTips.Count -eq 0) { [void]$list.Remove($lang) }
}
Set-WinUserLanguageList $list -Force

$own | ForEach-Object { Remove-Item $_.PSPath }

foreach ($dir in 'System32', 'SysWOW64') {
    $path = "$env:windir\$dir\$dll"
    if (Test-Path $path) {
        try { Remove-Item $path -Force }
        catch { Write-Warning "$path занят. Перезагрузите компьютер и удалите файл." }
    }
}
Write-Host 'Раскладка удалена.'
