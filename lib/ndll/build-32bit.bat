@echo off

echo Compiling "hxWindowColorMode-windows.ndll"...
echo.
haxelib run lime rebuild . windows -32

echo Compiling "hxWindowColorMode-mac.ndll"...
echo.
haxelib run lime rebuild . mac -32

echo Compiling "hxWindowColorMode-linux.ndll"...
echo.
haxelib run lime rebuild . linux -32

echo.
echo Done! Your ndll should be in "output/".
pause