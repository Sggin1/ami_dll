# Changelog

## HSend & TSend v1.1 (2025-01-09)

Build fixes for MinGW/g++ compatibility:

1. **Removed orphan `#pragma pack(push, 2)`** - Was missing closing `pop`, risked alignment issues on 64-bit (TY msm51)

2. **Added `-D_USRDLL` build flag** - Required for proper `__declspec(dllexport)`, functions weren't being exported

3. **Fixed `gSite` declaration** - Removed `static` keyword to match `extern` in Plugin.h

4. **Fixed `nID` → `nIDCode`** - Incorrect struct member name

5. **Fixed `CYCLIC_TYPE_AFL` → `PLUGIN_TYPE_AFL`** - Undefined macro, used correct SDK name

6. **Fixed `CYCLIC_ID` → `PIDCODE`** - Undefined macro, used correct SDK name

7. **Added `#include <windows.h>` to Plugin.h** - MinGW needs explicit Windows type definitions (COLORREF, LPCTSTR, HWND, etc.)

## HSend & TSend v1.0

Initial release.
