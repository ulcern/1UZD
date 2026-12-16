@echo off
if exist build rmdir /s /q build
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build
copy ..\sc\kursiokai.txt >nul
Dirbu.exe
pause
