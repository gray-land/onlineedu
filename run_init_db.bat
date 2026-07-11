@echo off

echo ============================================
echo Database Init Script
echo Executing database/init_db.sql...
echo ============================================
echo WARNING: This will drop and recreate all tables! Data will be lost!
echo ============================================

pause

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
    %MYSQL_CMD% -u %DB_USER% < database/init_db.sql
) else (
    %MYSQL_CMD% -u %DB_USER% -p%DB_PASSWORD% < database/init_db.sql
)

if %errorlevel% equ 0 (
    echo.
    echo Init succeeded!
) else (
    echo.
    echo Init failed. Check MySQL connection and SQL syntax.
)

pause