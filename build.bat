@echo off
echo Compiling C++ Task Manager...
g++ -o task_cli Task.cpp ImportantTask.cpp TaskManager.cpp main.cpp
if %errorlevel% neq 0 (
    echo Compilation failed!
    exit /b %errorlevel%
)
echo Compilation successful. Executable: task_cli.exe
