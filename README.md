[![Haxelib Version](https://img.shields.io/badge/haxelib-v0.2.3-blue)](https://lib.haxe.org/p/hxWindowColorMode/) [![Github repository](https://img.shields.io/badge/github-repo-blue?logo=github)](https://github.com/TBar09/hxWindowColorMode-main)

hxWindowColorMode
====

hxWindowColorMode is a haxelib containing C++ functions for setting the window header & border to dark mode, light mode, and even custom colors!

With this library, you are able to:

- Set the window title bar (header) to dark / light mode.
- Set the window header and border to custom colors.
- Set the window title bar text to custom colors.
- Set the corner style of the window.

## Installation

For stable releases, use:
`haxelib install hxWindowColorMode`

If you want to get the latest Github releases of hxWindowColorMode, use:
`haxelib git hxWindowColorMode https://github.com/TBar09/hxWindowColorMode-main.git`

### OpenFL / Haxeflixel projects

Add this to "project.xml` in your project's source code.
```xml
<haxelib name="hxWindowColorMode"/>
```
### Haxe Projects

Add this to `build.hxml`.
```hxml
-lib hxWindowColorMode
```

## Usage

All of the librarys' functions exists within this module:
`import hxwindowmode.WindowColorMode;`

### Docs

Here are the functions present in the haxelib currently (as of 0.2.3):

```haxe
/* Static Methods */

/**
 * Sets the window to dark mode.
 *
 * @return	Whether the method was successful.
 */
WindowColorMode.setDarkMode():Bool;

/**
 * Sets the window to light mode.
 *
 * @return	Whether the method was successful.
 */
WindowColorMode.setLightMode():Bool;

/**
 * Sets the active window to dark / light mode.
 * Use `setLightMode` and `setDarkMode` as shortcuts to this.
 *
 * @param	isDark			Whether to set the window to dark mode.
 *
 * @return	Whether the method was successful.
 */
WindowColorMode.setWindowColorMode(isDark:Bool = true):Bool;

/**
 * Sets the header and/or border to a color of your choosing (Only Windows 11 supports this).
 *
 * @param	color			The color of the window border/header. organized as [R (0 to 255), G (0 to 255), B (0 to 255)].
 * @param	setHeader		Whether to set the header to the specified color.
 * @param	setBorder		Whether to set the border to the specified color.
 */
WindowColorMode.setWindowBorderColor(color:Array<Int>, setHeader:Bool = true, setBorder:Bool = true):Void;

/**
 * Sets the window title text to a color of your choosing (Only Windows 11 supports this).
 *
 * @param   color			The color of the window border/header. organized as [R (0 to 255), G (0 to 255), B (0 to 255)].
 */
WindowColorMode.setWindowTitleColor(color:Array<Int>):Void;

/**
 * Sets the window's corners, usually rounded or square shaped (Only Windows 11 supports this).
 * Refer to the `WindowCornerType` enum abstract for available fields.
 *
 * @param	cornerType		The corner type to use.
 */
WindowColorMode.setWindowCornerType(cornerType:WindowCornerType = DEFAULT):Void;

/**
 * Resets the window. This is deprecated by `redrawWindowHeader`.
 */
WindowColorMode.resetScreenSize():Void;

/**
 * Redraws the window header. It is recommended to use this after running any of the functions above so the effect is drawn immediately.
 * (Windows 11 doesn't need this, but it's needed on Windows 10, or else the effect won't appear until you refocus the window).
 */
WindowColorMode.redrawWindowHeader():Void;

/**
 * Checks whether the os is using light mode.
 * NOTE: This gets the system's current settings for the theme,
 * not the current window's theme. Use `isDarkMode` for that.
 *
 * @return	Whether the os is in light mode.
 */
WindowColorMode.isDarkTheme():Bool;

/**
 * Checks whether the os is using dark mode.
 * Shortcut to `!isLightTheme()`.
 *
 * @return	Whether the os is in dark mode.
 */
WindowColorMode.isLightTheme():Bool;

/* Static Variables */

// Returns true if the window is in dark mode.
WindowColorMode.isDarkMode : Bool;

// Returns the current color of the header, empty if no color was set.
WindowColorMode.windowHeaderColor : Array<Int>;

// Returns the current color of the border, empty if no color was set.
WindowColorMode.windowBorderColor : Array<Int>;

// Returns the current color of the title text, empty if no color was set.
WindowColorMode.windowTitleColor : Array<Int>;

// Returns the current corner type of the window (Can also be Int).
WindowColorMode.windowCornerType : WindowCornerType;

// (Read-only) Returns if the current OS is under Windows 11.
WindowColorMode.isWindows10 : Bool;

// (Read-only) A special effect for `setWindowBorderColor` that will remove the drawing of the window border,
// making it possible to have a rounded window with no border.
WindowColorMode.WINDOW_COLOR_NONE : Array<Int> = [255, 255, 254];

// (Read-only) The effect for `setWindowBorderColor` and `setWindowTitleColor` that reset the colors to the system defaults.
WindowColorMode.WINDOW_COLOR_DEFAULT : Array<Int> = [255, 255, 255];
```

### Compatibility Tip

Note: Although this library already wraps conditionals (`#if #end`) around each function,
it is still advised to wrap hxWindowColorMode methods in:
```haxe
#if(cpp && windows)
// hxWindowColorMode method here
#end
```
To avoid incompatabilities when dealing with projects with multiple targets.

## Supported Targets

The C++ Windows (Through [Hxcpp](https://lib.haxe.org/p/hxcpp/)) and [Hashlink](https://hashlink.haxe.org/) (Through `hdll` libraries) targets are currently
supported as of version 0.2.3. More information is shared in the following sections.

### Hxcpp

This is the default mode that is used. Whenever you compile an executable using Hxcpp and this haxelib, all of the librarys' 
methods and variables work straight out of the box. This is the most straight-forward and fastest usage option.

### Hashlink

Newly added to version 0.2.3 is the addition of Hashlink support. A little more work has to be done for
it to work, unlike the C++ target.

<!--
Go into your hxWindowColorMode haxelib folder and get the prebuilt `windowColorMode.hdll` file from `lib/prebuilt/`.
(You can also get this file by going to the [haxelib's Github page](https://github.com/TBar09/hxWindowColorMode-main) and downloading it there!)
-->

Go into `lib/hdll/` and run the `build.bat` file. It will prompt you to enter the folder path that contains your
copy of Hashlink (Usually called `hl.exe`).

When you compiled a Hashlink executable with the hxWindowColorMode library enabled, go to where you compiled the
HL executable and paste the hdll there.

Unfortunately, there is no way to automatically drop the hdll into the outputs folder (For now, at least),
so you'll have to do this for your Hashlink projects and ship the hdll with the main executable if you decide
to share the executable.

### Ndll

Another newly added feature to version 0.2.3 is the addition of an `ndll` version of the library.

<!--
A prebuilt ndll is located in `lib/prebuilt/` and can be used with lime's [`CFFI`](https://api.haxeflixel.com/lime/system/CFFI.html) class (located in `lime.system`).
`CFFI` has a static function named [`load`](https://api.haxeflixel.com/lime/system/CFFI.html#load) that can load a function from the ndll.
-->

Go into `lib/ndll/` and run the `build.bat`/`build-32bit.bat` file. It will then compile an ndll for windows, linux, and macos. You are most likely going
to use the windows one (Because the others are just there for compatability reasons).

The ndll can be used with lime's [`CFFI`](https://api.haxeflixel.com/lime/system/CFFI.html) class (located in `lime.system`).
`CFFI` has a static function named [`load`](https://api.haxeflixel.com/lime/system/CFFI.html#load) that can load a function from the ndll.


```haxe
/**
 * @param	ndllPath	The full ndll path.
 * @param	funcName	The name of the function. You can look inside of "lib/ndll/project/common/ExternalInterface.cpp" for
 * 				a list of all the window color mode functions, as most were renamed for the ndll.
 * @param	argCount	The number of arguments the function has.
 *
 * @return  The function, if found.
 */
var setWindowBorderColor:Dynamic = lime.system.CFFI.load("./assets/hxWindowColorMode-windows.ndll", "set_window_title_color", 3);

// If the ndll or function is not found, or if the argument count is wrong, then the
// function will be null, so we do a check here. 
if(setWindowBorderColor != null) {
	setWindowBorderColor(255, 0, 0);
}
```

Just like with Hashlink's `hdll`, you need to supply the executable with the `ndll` yourself. This is usually
not necessary as the Hxcpp method is usually the more viable option.

However, there are scenarios where using an `ndll` is prefered, like in pre-compiled builds with
a built-in `ndll`-loading API. There, while the Hxcpp option requires the haxelib to be compiled into the build, using
an `ndll` is a precompiled, portable library that can be loaded on runtime through `CFFI`, without the need to recompile.

### Examples

Here is an example of setting the window to dark mode & redrawing the window header if on Windows 10.
```haxe
WindowColorMode.setDarkMode();

if(WindowColorMode.isWindows10) {
	WindowColorMode.redrawWindowHeader();
}
```

Here is an example of setting just the window's header to red.
```haxe
WindowColorMode.setWindowBorderColor([255, 0, 0], true, false);
```

Here is an example of setting the window's header and border to green when `create` is called,
then turns blue when `destroy` is called, while also setting the window's title text to the original
color of the header (which was green).
```haxe
function create() {
	//Set the header and border to green
	WindowColorMode.setWindowBorderColor([0, 255, 0], true, true);
}

function destroy() {
	//Set title color to whatever was saved as the current header color.
	WindowColorMode.setWindowTitleColor(WindowColorMode.windowHeaderColor);

	//Set the header and border to blue
	WindowColorMode.setWindowBorderColor([0, 0, 255], true, true);
}
```

Here is an example of changing the window header to dark or light mode depending on the system preferences:
```haxe
if(WindowColorMode.isLightTheme() == true) {
	WindowColorMode.setLightMode();
} else {
	WindowColorMode.setDarkMode();
}
```

Here is an example of setting the window's corners to non-round, just like Windows 10:
```haxe
WindowColorMode.setWindowCornerType(DONOTROUND);
```

## Extras

- Originally made as a [Psych Engine library](https://gamebanana.com/tools/17992).
- If you want to know more on the lua script version, [read the docs here](https://github.com/AlsoGhostglowDev/Ghost-s-Trash-Bin/blob/main/docs/windowcolordocs.md).
