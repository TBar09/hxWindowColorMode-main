#ifndef STATIC_LINK
#define IMPLEMENT_API
#endif

#if defined(HX_WINDOWS) || defined(HX_MACOS) || defined(HX_LINUX)
#define NEKO_COMPATIBLE
#endif

/* Includes */

#if defined(HX_WINDOWS)
#include <Windows.h>
#include <dwmapi.h>
#include <vector>
#include <stdexcept>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "Advapi32.lib")
#endif

#include <hx/CFFI.h>
#include <hx/CFFIPrime.h>

/* Functions */

static value set_window_color_mode(bool isDarkMode)
{
	#if defined(HX_WINDOWS)
	HWND window = GetActiveWindow();
	int isDark = (isDarkMode ? 1 : 0);
	bool hasChanged = (DwmSetWindowAttribute(window, 19, &isDark, sizeof(isDark)) == S_OK);

	if (!hasChanged)
	{
		hasChanged = (DwmSetWindowAttribute(window, 20, &isDark, sizeof(isDark)) == S_OK);
	}
	UpdateWindow(window);

	return alloc_bool(hasChanged);
	#else
	return alloc_bool(false);
	#endif
}
DEFINE_PRIME1(set_window_color_mode);

static void set_window_border_color(int r, int g, int b, bool setHeader, bool setBorder)
{
	#if defined(HX_WINDOWS)
	HWND window = GetActiveWindow();
	auto finalColor = RGB(r, g, b);

	if (setHeader)
		DwmSetWindowAttribute(window, 35, &finalColor, sizeof(COLORREF));
	if (setBorder)
		DwmSetWindowAttribute(window, 34, &finalColor, sizeof(COLORREF));

	UpdateWindow(window);
	#endif
}
DEFINE_PRIME5v(set_window_border_color);

static void set_window_title_color(int r, int g, int b)
{
	#if defined(HX_WINDOWS)
	HWND window = GetActiveWindow();
	auto finalColor = RGB(r, g, b);

	DwmSetWindowAttribute(window, 36, &finalColor, sizeof(COLORREF));
	UpdateWindow(window);
	#endif
}
DEFINE_PRIME3v(set_window_title_color);

static void set_window_corner_type(int cornerType)
{
	#if defined(HX_WINDOWS)
	HWND window = GetActiveWindow();

	DwmSetWindowAttribute(window, 33, &cornerType, sizeof(cornerType));
	UpdateWindow(window);
	#endif
}
DEFINE_PRIME1v(set_window_corner_type);

static void update_window()
{
	#if defined(HX_WINDOWS)
	UpdateWindow(GetActiveWindow());
	#endif
}
DEFINE_PRIME0v(update_window);

static value get_major_windows_version()
{
	#if defined(HX_WINDOWS)
	double ret = -1.0;
	NTSTATUS(WINAPI *RtlGetVersion)(LPOSVERSIONINFOEXW);
	OSVERSIONINFOEXW osInfo;

	*(FARPROC*)&RtlGetVersion = GetProcAddress(GetModuleHandleA("ntdll"), "RtlGetVersion");

	if(NULL == RtlGetVersion)
		return alloc_float(ret);

	osInfo.dwOSVersionInfoSize = sizeof(osInfo);
	if(RtlGetVersion(&osInfo) == 0x00000000) //STATUS_SUCCESS
	{
		ret = (double)osInfo.dwMajorVersion;
	}
	return alloc_float(ret);
	#else
	return alloc_float(-1.0);
	#endif
}
DEFINE_PRIME0(get_major_windows_version);

static value is_light_theme()
{
	#if defined(HX_WINDOWS)
	// The value is expected to be a REG_DWORD, which is a signed 32-bit little-endian
	auto buffer = std::vector<char>(4);
	auto cbData = static_cast<DWORD>(buffer.size() * sizeof(char));
	auto res = RegGetValueW(
		HKEY_CURRENT_USER,
		L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
		L"AppsUseLightTheme",
		RRF_RT_REG_DWORD, // expected value type
		nullptr,
		buffer.data(),
		&cbData);

	if (res != ERROR_SUCCESS)
	{
		// throw std::runtime_error("Error: error_code=" + std::to_string(res));
		return alloc_bool(false);
	}

	// convert bytes written to our buffer to an int, assuming little-endian
	auto i = int(buffer[3] << 24 |
				 buffer[2] << 16 |
				 buffer[1] << 8 |
				 buffer[0]);

	return alloc_bool(i == 1);
	#else
	return alloc_bool(false);
	#endif
}
DEFINE_PRIME0(is_light_theme);



/* Fixes Neko Init */
extern "C" void hxwindowcolormode_main () {
	val_int(0);
}
DEFINE_ENTRY_POINT(hxwindowcolormode_main);



extern "C" int hxwindowcolormode_register_prims () { return 0; }