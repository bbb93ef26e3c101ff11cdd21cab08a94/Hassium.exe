#pragma once
#define RGBQUAD _RGBQUAD
#define _USE_MATH_DEFINES
#include <Windows.h>
#include <Shlwapi.h>
#include <Math.h>
#include <Time.h>
#undef RGBQUAD

#include "defs.h"
#include "audio.h"
#include "colors.h"
#include "shaders.h"
#include "destruction.h"

HWND hwndDesktop;
HDC hdcScreen;
INT nWidth, nHeight;

#pragma comment(lib, "Msimg32.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "WinMM.lib")
