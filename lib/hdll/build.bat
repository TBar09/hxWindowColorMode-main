@echo off

set /p HL_EXE_FOLDER=Enter a folder containing a Hashlink executable: 

if exist "%HL_EXE_FOLDER%\\" (
	echo Compiling "windowColorMode.hdll"...
	echo.

	@echo on
	haxelib run hxcpp build_hashlink.xml -D HASHLINK="%HL_EXE_FOLDER%"
	@echo off

	echo.
	echo Done! Your hdll should be in "output/[platform]/".
) else (
	echo.
	echo Error: "%HL_EXE_FOLDER%" is not a folder!
)

pause