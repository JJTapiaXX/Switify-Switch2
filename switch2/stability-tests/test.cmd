@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++20 /EHsc /I switch2\stability-tests /I targets\switch /I vendor\cspot\bell\main\audio-sinks\include switch2\stability-tests\audio.cpp /Fe:audio-test.exe && audio-test.exe
