@echo off
echo.
echo  ================================================
echo    CANTEEN PRE-ORDER SYSTEM - Build ^& Run
echo  ================================================
echo.
echo  Compiling...

g++ -std=c++17 -Wall -Iinclude ^
    src/Printer.cpp ^
    src/FoodItem.cpp ^
    src/VegItem.cpp ^
    src/NonVegItem.cpp ^
    src/Beverage.cpp ^
    src/Token.cpp ^
    src/Student.cpp ^
    src/Order.cpp ^
    src/WaitlistEntry.cpp ^
    src/FileHandler.cpp ^
    src/CanteenManager.cpp ^
    src/main.cpp ^
    -o CanteenSystem.exe

if %ERRORLEVEL% equ 0 (
    echo  [OK]  Compiled successfully!
    echo.
    echo  ================================================
    echo.
    CanteenSystem.exe
) else (
    echo  [ERR] Compilation failed! Check errors above.
    echo.
    pause
)
