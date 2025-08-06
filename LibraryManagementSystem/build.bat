@echo off
echo Cleaning previous build...
del *.o
del library_system.exe 2>nul

echo Compiling source files...
g++ -std=c++11 -c LibrarySystem.cpp
g++ -std=c++11 -c Book.cpp
g++ -std=c++11 -c User.cpp
g++ -std=c++11 -c main.cpp

echo Linking object files...
g++ -std=c++11 main.o LibrarySystem.o Book.o User.o -o library_system

if %errorlevel% equ 0 (
    echo Build successful!
    echo Running program...
    library_system
) else (
    echo Build failed with error: %errorlevel%
)