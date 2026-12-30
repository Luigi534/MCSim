@echo off
rem the full world on the processor (build\mccuda_cpu.dll): no card, no CUDA
if "%VSCMD_VER%"=="" for %%d in ("%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools" "%ProgramFiles%\Microsoft Visual Studio\2022\Community") do if exist "%%~d\VC\Auxiliary\Build\vcvars64.bat" call "%%~d\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d %~dp0
if not exist build mkdir build
cl /nologo /c /O2 /EHsc /std:c++17 /bigobj /Iinclude src\world\generated_registries.cpp /Fo:build\registries_cpu.obj
cl /nologo /LD /O2 /fp:precise /EHsc /std:c++17 /bigobj /Iinclude src\world\mccuda_cpu.cpp build\registries_cpu.obj /Fo:build\mccuda_cpu.obj /Fe:build\mccuda_cpu.dll
exit /b %errorlevel%
