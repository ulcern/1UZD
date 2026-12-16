@echo off
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
if exist build\Release\Dirbu.exe (cd build\Release) else (cd build)
copy ..\sc\kursiokai.txt >nul 2>nul
copy ..\..\sc\kursiokai.txt >nul 2>nul
Dirbu.exe
pause
