@echo off

REM Prac 2 batch file
REM LD MABESELE

REM The following command deletes the gcm.cache directory and all its contents
REM or subdirectories (/s) quietly (/q)

rmdir /s /q gcm.cache
REM Create the bin directory if it doesn't exist
if not exist "..\bin" mkdir "..\bin"

REM Create the output directory if it doesn't exist
if not exist "..\output" mkdir "..\output"

echo Compiling.

g++ -std=c++20 -fmodules-ts LibUtility.cpp UJImage.cpp main.cpp -o ..\bin\app.exe
echo Running.

..\bin\app.exe REM > ..\output\image.ppm 
pause
REM ..\bin\app > image.ppm