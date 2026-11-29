@echo off
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src\*.cpp -o ballroom.exe
if %errorlevel% neq 0 exit /b %errorlevel%
echo Built ballroom.exe successfully.
