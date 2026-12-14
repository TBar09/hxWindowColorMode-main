@echo off

echo Compiling "hxWindowColorMode-windows.ndll"...
echo.
haxelib run lime rebuild . windows

echo Compiling "hxWindowColorMode-mac.ndll"...
echo.
haxelib run lime rebuild . mac

echo Compiling "hxWindowColorMode-linux.ndll"...
echo.
haxelib run lime rebuild . linux

echo.
echo Done! Your ndll should be in "output/".
pause