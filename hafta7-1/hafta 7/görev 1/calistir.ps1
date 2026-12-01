$ErrorActionPreference = 'Stop'
Set-Location -LiteralPath $PSScriptRoot
$compiler = Get-Command g++.exe -ErrorAction SilentlyContinue
if (-not $compiler) {
    $compilerPath = 'C:\msys64\ucrt64\bin\g++.exe'
} else {
    $compilerPath = $compiler.Source
}
if (-not (Test-Path -LiteralPath $compilerPath)) { throw 'C++ derleyicisi bulunamadi. CMake ile derleyebilirsiniz.' }
$binPath = Split-Path $compilerPath
$prefixPath = Split-Path $binPath
$env:PATH = "$binPath;$env:PATH"
& $compilerPath -std=c++17 -O2 main.cpp "-I$prefixPath/include/opencv4" "-L$prefixPath/lib" -lopencv_core -lopencv_imgproc -lopencv_imgcodecs -o program.exe
if ($LASTEXITCODE -ne 0) { throw 'Derleme basarisiz. OpenCV kurulumunu kontrol edin.' }
& .\program.exe
if ($LASTEXITCODE -ne 0) { throw 'Program tamamlanamadi.' }
