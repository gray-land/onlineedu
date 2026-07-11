@echo off

echo ============================================
echo Database Update Script
echo Executing database/update_log.sql...
echo ============================================

if exist database\db_config.bat (
    call database\db_config.bat
    echo Using config: database\db_config.bat
) else (
    set DB_USER=root
    set DB_PASSWORD=
    set DB_NAME=onlineedu
    set MYSQL_PATH=mysql
    echo Using default config
)

if "%MYSQL_PATH%"=="" (
    set MYSQL_CMD=mysql
) else (
    set MYSQL_CMD="%MYSQL_PATH%\mysql.exe"
)

if "%DB_PASSWORD%"=="" (
    %MYSQL_CMD% -u %DB_USER% %DB_NAME% < database/update_log.sql
) else (
    %MYSQL_CMD% -u %DB_USER% -p%DB_PASSWORD% %DB_NAME% < database/update_log.sql
)

if %errorlevel% equ 0 (
    echo.
    echo Update succeeded!
) else (
    echo.
    echo Update failed. Check MySQL connection and SQL syntax.
)

pause