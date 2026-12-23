@echo off
set "PATH=C:\raylib\w64devkit\bin;%PATH%"
g++ src/main.cpp src/level.cpp -o game.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm && game.exe
