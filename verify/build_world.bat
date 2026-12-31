@echo off
rem World generation: every float in the game's order, so no fast math and no fused multiply-adds, neither here nor on the card
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cd /d %~dp0..
if not exist build\verify mkdir build\verify
if "%1"=="gpu" goto gpu
if "%1"=="decorate" goto decorate
cl /nologo /LD /O2 /fp:precise /EHsc /std:c++17 /bigobj /MD /Iinclude verify\world_cpu.cpp /Fo:build\verify\world_cpu.obj /Fe:build\verify\world_cpu.dll
exit /b %errorlevel%
:gpu
"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.8\bin\nvcc.exe" -O2 -fmad=false -std=c++17 -arch=sm_89 --split-compile 0 --cudart static -Iinclude -Xcompiler "/MD /O2 /fp:precise /EHsc /bigobj" --shared -o build\verify\world.dll verify\world.cu
exit /b %errorlevel%
:decorate
"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.8\bin\nvcc.exe" -O2 -fmad=false -std=c++17 -arch=sm_89 --split-compile 0 --cudart static -Iinclude -Xcompiler "/MD /O2 /fp:precise /EHsc /bigobj" --time build\verify\decorate-time.csv --shared -o build\verify\world_decorate.dll verify\world_decorate.cu
exit /b %errorlevel%
