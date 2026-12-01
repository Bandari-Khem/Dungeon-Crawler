$ErrorActionPreference = "Stop"

$cl = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.51.36231\bin\Hostx64\x64\cl.exe"
$link = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.51.36231\bin\Hostx64\x64\link.exe"
$srcDir = "D:\dungeon-crawler\src"
$binDir = "D:\dungeon-crawler\bin"
$incDir = "D:\dungeon-crawler\include"

Write-Host "=== Building Dungeon Crawler ==="
Write-Host "Compiler: $cl"

$files = @("utils.c", "player.c", "map.c", "monster.c", "engine.c", "main.c")
$objs = @()

foreach ($f in $files) {
    $src = Join-Path $srcDir $f
    $obj = Join-Path $binDir ($f -replace '\.c$', '.obj')
    Write-Host "Compiling $f..."
    & $cl /nologo /std:c11 /I $incDir /W3 /c $src /Fo$obj
    $objs += $obj
}

Write-Host "Linking..."
& $link /nologo /OUT:"$binDir\dungeon_crawler.exe" $objs

Write-Host ""
Write-Host "=== BUILD SUCCESSFUL ==="
Get-Item "$binDir\dungeon_crawler.exe" | Select-Object Length, LastWriteTime