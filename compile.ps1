$cl = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.51.36231\bin\Hostx64\x64\cl.exe"
$srcDir = "D:\dungeon-crawler\src"
$binDir = "D:\dungeon-crawler\bin"
$incDir = "D:\dungeon-crawler\include"

# Find Universal CRT and Windows SDK include/lib paths dynamically
$vcvars = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"

# Let's use vcvarsall.bat to setup environment variables in a cmd session and export them, or invoke cl via vcvars64.bat
Write-Host "Building with MSVC via vcvars64..."
$cmd = '"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" && cl.exe /nologo /std:c11 /I"' + $incDir + '" /W3 /c "' + $srcDir + '\utils.c" /Fo"' + $binDir + '\utils.obj"'
cmd.exe /c $cmd
