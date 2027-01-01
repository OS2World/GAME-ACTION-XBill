@echo off
set UNIXROOT=C:
set EMXOMFLD_TYPE=WLINK
set EMXOMFLD_LINKER=wl.exe
set EMXOMFLD_PRELINK=0
set PATH=C:\usr\bin;%PATH%
make -k -f makefile.gcc > compile.log 2>&1
echo BUILD-DONE >> compile.log
