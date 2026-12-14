package hxwindowmode.backend;

#if cpp
@:buildXml("<include name='${haxelib:hxWindowColorMode}/src/hxwindowmode/backend/build.xml' />")
@:include("windowbackend.hpp")
#end
@:allow(hxwindowmode.WindowColorMode)
extern class WindowBackend {
	#if cpp
	@:native("nativeWindowColorMode::setWindowColorMode")
	#else
	@:hlNative('windowColorMode', 'set_window_color_mode')
	#end
	private static function setWindowColorMode(isDarkMode:Bool):Bool;

	#if cpp
	@:native("nativeWindowColorMode::setWindowBorderColor")
	private static function setWindowBorderColor(color:Array<Int>, setHeader:Bool, setBorder:Bool):Void;
	#elseif hl
	@:hlNative('windowColorMode', 'set_window_border_color')
	private static function setWindowBorderColor(r:Int, g:Int, b:Int, setHeader:Bool, setBorder:Bool):Void;
	#end

	#if cpp
	@:native("nativeWindowColorMode::setWindowTitleColor")
	private static function setWindowTitleColor(color:Array<Int>):Void;
	#elseif hl
	@:hlNative('windowColorMode', 'set_window_title_color')
	private static function setWindowTitleColor(r:Int, g:Int, b:Int):Void;
	#end

	#if cpp
	@:native("nativeWindowColorMode::setWindowCornerType")
	#elseif hl
	@:hlNative('windowColorMode', 'set_window_corner_type')
	#end
	private static function setWindowCornerType(cornerType:Int):Void;

	#if cpp
	@:native("nativeWindowColorMode::updateWindow")
	#elseif hl
	@:hlNative('windowColorMode', 'update_window')
	#end
	private static function updateWindow():Void;

	#if cpp
	@:native("nativeWindowColorMode::getMajorWindowsVersion")
	#elseif hl
	@:hlNative('windowColorMode', 'get_major_windows_version')
	#end
	private static function getMajorWindowsVersion():Float;

	#if cpp
	@:native("nativeWindowColorMode::isLightTheme")
	#elseif hl
	@:hlNative('windowColorMode', 'is_light_theme')
	#end
	private static function isLightTheme():Bool;
}
