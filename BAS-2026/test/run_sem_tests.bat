@echo off
cls
chcp 1251 > nul

REM Если тесты лежат в подпапке SemTest рядом с батником — работаем с ней
set "TEST_DIR=%~dp0SemTest"
set "LOG_ALL=%TEST_DIR%\LOG.txt"
set "ERR_ALL=%TEST_DIR%\ERR.txt"

if exist "%LOG_ALL%" del "%LOG_ALL%"
if exist "%ERR_ALL%" del "%ERR_ALL%"

echo === ЗАПУСК ТЕСТОВ ОШИБОК (1..25) ===

REM Прогоняем тесты с 1 по 25 (пропускаем отсутствующие номера, если их меньше)
for /L %%i in (1, 1, 25) do (
    if exist "%TEST_DIR%\%%i.txt" (
        echo [Тест %%i.txt] >> "%LOG_ALL%"
        BAS-2026.exe -in:"%TEST_DIR%\%%i.txt" >> "%LOG_ALL%" 2>&1
    )
    if exist "%TEST_DIR%\%%i.bas" (
        echo [Тест %%i.bas] >> "%LOG_ALL%"
        BAS-2026.exe -in:"%TEST_DIR%\%%i.bas" >> "%LOG_ALL%" 2>&1
    )
)

echo === СБОР ОШИБОК ИЗ ЛОГОВ ===

REM Ищем все строки ошибок (200-е лексер, 300-е LibLoader, 600-е MFST, 700-е семантика)
for /L %%i in (1, 1, 25) do (
    if exist "%TEST_DIR%\%%i.txt.log" (
        findstr /R "[2367][0-9][0-9]: " "%TEST_DIR%\%%i.txt.log" >> "%ERR_ALL%"
    )
    if exist "%TEST_DIR%\%%i.bas.log" (
        findstr /R "[2367][0-9][0-9]: " "%TEST_DIR%\%%i.bas.log" >> "%ERR_ALL%"
    )
)

echo.
echo === СПИСОК ПОЙМАННЫХ ОШИБОК (ERR.txt) ===
echo ---------------------------------------------------
if exist "%ERR_ALL%" (
    type "%ERR_ALL%"
) else (
    echo Ошибки в логах не найдены.
)
echo ---------------------------------------------------
pause
