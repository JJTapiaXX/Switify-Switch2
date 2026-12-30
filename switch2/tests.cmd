@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++20 /EHsc /I..\phase2\common\include ..\phase2\common\source\service_core.cpp ..\phase2\tests\service_core_tests.cpp /Fe:core-tests.exe && core-tests.exe
