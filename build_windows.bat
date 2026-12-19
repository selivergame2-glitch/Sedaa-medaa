@echo off
if "%GDK%"=="" (
  echo Please set GDK to your SGDK installation folder.
  echo Example: set GDK=C:\sgdk
  exit /b 1
)
make
