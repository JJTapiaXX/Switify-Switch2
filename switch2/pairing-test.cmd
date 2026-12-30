@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++20 /EHsc /I..\app\src /I..\vendor\cspot\bell\external\nlohmann_json\include pairing-test.cpp /Fe:pairing-test.exe && pairing-test.exe
