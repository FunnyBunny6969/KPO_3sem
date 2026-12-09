@echo off
cls

chcp 1251 > nul
echo == SET Windows-1251 ==

if exist SemTest\LOG.txt del SemTest\LOG.txt
if exist SemTest\ERR.txt del SemTest\ERR.txt

for /L %%i in (1, 1, 21) do (
    BAS-2026.exe -in:SemTest\%%i.txt >> SemTest\LOG.txt 2>&1
)

for /L %%i in (1, 1, 21) do (
    findstr /R "7[0-9][0-9]: " SemTest\%%i.txt.log >> SemTest\ERR.txt
)

type SemTest\ERR.txt
echo == END ==
