@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cd /d %~dp0..
if not exist build\verify mkdir build\verify
cl /nologo /c /O2 /EHsc /std:c++17 /bigobj /MD /Iinclude src\world\generated_registries.cpp /Fo:build\registries_cpu.obj
cl /nologo /LD /O2 /fp:precise /EHsc /std:c++17 /bigobj /MD /Iinclude verify\verify_cpu.cpp build\registries_cpu.obj /Fo:build\verify\verify_cpu.obj /Fe:build\verify\verify_cpu.dll
if "%1"=="cpu" exit /b %errorlevel%
"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.8\bin\nvcc.exe" -O2 --use_fast_math -std=c++17 -arch=sm_89 --cudart static -Iinclude -Xcompiler "/MD /O2 /EHsc /bigobj" --shared -o build\verify\verify.dll verify\verify.cu build\registries_cpu.obj
exit /b %errorlevel%
