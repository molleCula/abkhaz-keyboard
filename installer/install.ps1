# Installs the Apswa keyboard and adds Abkhaz as a separate input language.
$ErrorActionPreference = 'Stop'
$code = 0
Start-Transcript -Path (Join-Path $PSScriptRoot 'install.log') -Force | Out-Null

try {
    if ($env:PROCESSOR_ARCHITECTURE -eq 'ARM64') { throw 'ARM64 Windows пока не поддерживается.' }
    if ([Environment]::Is64BitOperatingSystem -and -not [Environment]::Is64BitProcess) {
        throw 'Запустите install.cmd из проводника (нужен 64-битный PowerShell).'
    }

    $dll = 'kbdapswa.dll'

    # Windows keeps a loaded layout DLL locked against overwriting, so move an old one aside.
    function Install-Dll($source, $dir) {
        Get-ChildItem "$dir\$dll.old*" | Remove-Item -Force -ErrorAction SilentlyContinue
        if (Test-Path "$dir\$dll") {
            Rename-Item "$dir\$dll" "$dll.old$(Get-Random)"
        }
        Copy-Item $source "$dir\$dll"
    }
    if ([Environment]::Is64BitOperatingSystem) {
        Install-Dll "$PSScriptRoot\amd64\$dll" "$env:windir\System32"
        Install-Dll "$PSScriptRoot\wow64\$dll" "$env:windir\SysWOW64"
    } else {
        Install-Dll "$PSScriptRoot\i386\$dll" "$env:windir\System32"
    }

    # Register the layout, reusing our own entry if it is already there.
    $root = 'HKLM:\SYSTEM\CurrentControlSet\Control\Keyboard Layouts'
    $keys = Get-ChildItem $root
    $own = $keys | Where-Object { $_.GetValue('Layout File') -eq $dll } | Select-Object -First 1
    if ($own) {
        $klid = $own.PSChildName
    } else {
        $n = 0
        do { $klid = 'a{0:x3}0c00' -f $n; $n++ } while (Test-Path "$root\$klid")
        $used = $keys | ForEach-Object { $_.GetValue('Layout Id') } | Where-Object { $_ }
        $id = 0xC0
        while ($used -contains ('{0:x4}' -f $id)) { $id++ }
        New-Item "$root\$klid" | Out-Null
        Set-ItemProperty "$root\$klid" 'Layout Id' ('{0:x4}' -f $id)
    }
    Set-ItemProperty "$root\$klid" 'Layout File' $dll
    Set-ItemProperty "$root\$klid" 'Layout Text' 'Apswa'
    Write-Host "Раскладка зарегистрирована: $klid"

    # Add the Abkhaz language. Other languages stay as they are.
    $list = Get-WinUserLanguageList
    if (-not ($list | Where-Object { $_.LanguageTag -like 'ab*' })) {
        $list.Add('ab')
        Set-WinUserLanguageList $list -Force
    }
    $list = Get-WinUserLanguageList
    $lang = $list | Where-Object { $_.LanguageTag -like 'ab*' } | Select-Object -First 1
    if (-not $lang) { throw 'Windows не добавил абхазский язык.' }

    # Abkhaz has no fixed language id, so take the one Windows assigned to it.
    $langId = $null
    if ($lang.InputMethodTips.Count -gt 0) {
        $langId = $lang.InputMethodTips[0].Split(':')[0]
    } else {
        $profileKey = "HKCU:\Control Panel\International\User Profile\$($lang.LanguageTag)"
        $transient = (Get-ItemProperty $profileKey -ErrorAction SilentlyContinue).TransientLangId
        if ($transient) { $langId = '{0:X4}' -f $transient }
    }
    if (-not $langId) { $langId = '2000' }

    $lang.InputMethodTips.Clear()
    $lang.InputMethodTips.Add("${langId}:$klid")
    Set-WinUserLanguageList $list -Force

    Write-Host ''
    Write-Host 'Список языков после установки:'
    Get-WinUserLanguageList | ForEach-Object {
        Write-Host ('  {0}  {1}  {2}' -f $_.LanguageTag, $_.Autonym, ($_.InputMethodTips -join ', '))
    }
    $after = Get-WinUserLanguageList | Where-Object { $_.LanguageTag -like 'ab*' }
    if ($after.InputMethodTips -notcontains "${langId}:$klid") {
        Write-Warning 'Windows не привязал раскладку к абхазскому языку. Пришлите файл install.log.'
        $code = 2
    } else {
        Write-Host ''
        Write-Host 'Готово. Выйдите из Windows и войдите снова.'
    }
} catch {
    Write-Host "Ошибка: $_" -ForegroundColor Red
    $code = 1
} finally {
    Stop-Transcript | Out-Null
}
exit $code
