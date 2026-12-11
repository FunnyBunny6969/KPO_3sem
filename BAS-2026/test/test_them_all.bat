@echo off
cls
chcp 1251 > nul

echo === ÑÈÍÒÀÊÑÈ×ÅÑÊÈÅ ÒÅÑÒÛ (SinTest) ===
if exist err.tmp del err.tmp
for %%f in (SinTest\*.bas) do (
    call bas "%%f" > nul
    findstr /R "[2367][0-9][0-9]: " "%%f.log" >> err.tmp
)
sort err.tmp

echo.
echo === ÑÅÌÀÍÒÈ×ÅÑÊÈÅ ÒÅÑÒÛ (SemTest) ===
if exist err.tmp del err.tmp
for %%f in (SemTest\*.bas) do (
    call bas "%%f" > nul
    findstr /R "[2367][0-9][0-9]: " "%%f.log" >> err.tmp
)
sort err.tmp

echo.
echo === ËÅÊÑÈ×ÅÑÊÈÅ ÒÅÑÒÛ (LexTest) ===
if exist err.tmp del err.tmp
for %%f in (LexTest\*.bas) do (
    call bas "%%f" > nul
    findstr /R "[2367][0-9][0-9]: " "%%f.log" >> err.tmp
)
sort err.tmp

echo.
echo ===  ÒÅÑÒÛ LIBLOADER (LibLoaderTest) ===
if exist err.tmp del err.tmp
for %%f in (LibLoaderTest\*.bas) do (
    call bas "%%f" > nul
    findstr /R "[2367][0-9][0-9]: " "%%f.log" >> err.tmp
)
sort err.tmp


if exist err.tmp del err.tmp

pause
