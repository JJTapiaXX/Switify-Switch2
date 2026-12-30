@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set P=..\vendor\cspot\pregen
set N=..\vendor\cspot\bell\external\nanopb
cl /nologo /std:c11 /DPB_FIELD_32BIT /DPB_ENABLE_MALLOC /I%N% /I%P% welcome.c %N%\pb_common.c %N%\pb_decode.c %P%\protobuf\authentication.pb.c /Fe:welcome.exe && welcome.exe && echo PASS
