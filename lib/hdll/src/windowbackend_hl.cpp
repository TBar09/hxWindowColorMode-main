#define HL_NAME(n) windowColorMode_##n

#include <hl.h>
#include <string>
#include <map>

#define UNICODE
#define _UNICODE

/* Includes */

#ifdef _WIN32

#include <Windows.h>
#include <dwmapi.h>
#include <vector>
#include <stdexcept>

#endif

/* Library imports */

#ifdef _WIN32

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "Advapi32.lib")

#endif

/* Functions */

HL_PRIM bool HL_NAME(set_window_color_mode)(bool isDarkMode)
{
	#ifdef _WIN32
	HWND window = GetActiveWindow();
	int isDark = (isDarkMode ? 1 : 0);
	bool hasChanged = (DwmSetWindowAttribute(window, 19, &isDark, sizeof(isDark)) == S_OK);

	if (!hasChanged)
	{
		hasChanged = (DwmSetWindowAttribute(window, 20, &isDark, sizeof(isDark)) == S_OK);
	}
	UpdateWindow(window);

	return hasChanged;
	#else
	return false;
	#endif
}

HL_PRIM void HL_NAME(set_window_border_color)(int r, int g, int b, bool setHeader, bool setBorder)
{
	#ifdef _WIN32
	HWND window = GetActiveWindow();
	auto finalColor = RGB(r, g, b);

	if (setHeader)
		DwmSetWindowAttribute(window, 35, &finalColor, sizeof(COLORREF));
	if (setBorder)
		DwmSetWindowAttribute(window, 34, &finalColor, sizeof(COLORREF));

	UpdateWindow(window);
	#endif
}

HL_PRIM void HL_NAME(set_window_title_color)(int r, int g, int b)
{
	#ifdef _WIN32
	HWND window = GetActiveWindow();
	auto finalColor = RGB(r, g, b);

	DwmSetWindowAttribute(window, 36, &finalColor, sizeof(COLORREF));
	UpdateWindow(window);
	#endif
}

HL_PRIM void HL_NAME(set_window_corner_type)(int cornerType)
{
	#ifdef _WIN32
	HWND window = GetActiveWindow();

	DwmSetWindowAttribute(window, 33, &cornerType, sizeof(cornerType));
	UpdateWindow(window);
	#endif
}

HL_PRIM void HL_NAME(update_window)(_NO_ARG)
{
	#ifdef _WIN32
	UpdateWindow(GetActiveWindow());
	#endif
}

HL_PRIM double HL_NAME(get_major_windows_version)(_NO_ARG)
{
	#ifdef _WIN32
	double ret = -1.0;
	NTSTATUS(WINAPI *RtlGetVersion)(LPOSVERSIONINFOEXW);
	OSVERSIONINFOEXW osInfo;

	*(FARPROC*)&RtlGetVersion = GetProcAddress(GetModuleHandleA("ntdll"), "RtlGetVersion");

	if(NULL == RtlGetVersion)
		return ret;

	osInfo.dwOSVersionInfoSize = sizeof(osInfo);
	if(RtlGetVersion(&osInfo) == 0x00000000) //STATUS_SUCCESS
	{
		ret = (double)osInfo.dwMajorVersion;
	}
	return ret;
	#else
	return -1.0;
	#endif
}

HL_PRIM bool HL_NAME(is_light_theme)(_NO_ARG)
{
	#ifdef _WIN32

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
		throw std::runtime_error("Error: error_code=" + std::to_string(res));
	}

	// convert bytes written to our buffer to an int, assuming little-endian
	auto i = int(buffer[3] << 24 |
				 buffer[2] << 16 |
				 buffer[1] << 8 |
				 buffer[0]);

	return i == 1;
	#else
	return false;
	#endif
}

/* Primitive defines */

DEFINE_PRIM(_BOOL, set_window_color_mode, _BOOL)
DEFINE_PRIM(_VOID, set_window_border_color, _I32 _I32 _I32 _BOOL _BOOL)
DEFINE_PRIM(_VOID, set_window_title_color, _I32 _I32 _I32)
DEFINE_PRIM(_VOID, set_window_corner_type, _I32)
DEFINE_PRIM(_VOID, update_window, _NO_ARG)
DEFINE_PRIM(_F64, get_major_windows_version, _NO_ARG)
DEFINE_PRIM(_BOOL, is_light_theme, _NO_ARG)
