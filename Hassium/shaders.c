#include "hassium.h"

VOID
WINAPI
ExecuteGdiShader(
	HDC hdcScreen,
	INT nWidth,
	INT nHeight,
	SHADER HassiumShader,
	PAYLOAD HassiumPayload,
	DWORD dwTime
) {
	HDC hdcMem = CreateCompatibleDC(hdcScreen);
	HANDLE hHeap = GetProcessHeap();
	SIZE_T nSize = nWidth * nHeight * sizeof(DWORD);
	BITMAPINFO bmi = { 0 };
	bmi.bmiHeader.biSize = sizeof(BITMAPINFO);
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = nWidth;
	bmi.bmiHeader.biHeight = nHeight;
	PRGBQUAD rgbSrc = (PRGBQUAD)HeapAlloc(hHeap, 0, nSize), rgbDst;
	HBITMAP hbm = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &rgbDst, NULL, 0);
	SelectObject(hdcMem, hbm);
	LARGE_INTEGER nCurrent, nStart, nFreq;
	QueryPerformanceFrequency(&nFreq);
	QueryPerformanceCounter(&nStart);
	for (INT t = 0;; t++) 
	{
		QueryPerformanceCounter(&nCurrent);
		if (((nCurrent.QuadPart - nStart.QuadPart) * 1000 / nFreq.QuadPart) >= dwTime)
			break;
			
		if (HassiumPayload != NULL) HassiumPayload(t, nWidth, nHeight, hdcScreen, hdcMem);
		else BitBlt(hdcMem, 0, 0, nWidth, nHeight, hdcScreen, 0, 0, SRCCOPY);

		memcpy(rgbSrc, rgbDst, nSize);
		HassiumShader(t, nWidth, nHeight, hdcMem, hbm, rgbSrc, rgbDst);
		BitBlt(hdcScreen, 0, 0, nWidth, nHeight, hdcMem, 0, 0, SRCCOPY);
	}
	HeapFree(hHeap, 0, rgbSrc);
	DeleteDC(hdcMem);
	DeleteObject(hbm);
	RedrawWindow(hwndDesktop, NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
	Sleep(10);
}

VOID
WINAPI
Shader1(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			HSLCOLOR hsl = RGBToHSL(rgbPixels);
			hsl.h = fmodf((DOUBLE)t / 16.0f + (FLOAT)(500) / 2000, 1.0);
			rgbPixels = HSLToRGB(hsl);
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader2(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	FLOAT _t = t * 24.f;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			HSLCOLOR hsl = RGBToHSL(rgbPixels);
			hsl.h = fmodf((DOUBLE)t / 60 + (_t + hsl.h) + (FLOAT)((INT)_t + y & x ^ y + (INT)_t) / 9000, 1.0);
			hsl.s = 1.f;
			rgbPixels = HSLToRGB(hsl);
			rgbPixels.rgb += hsl.h;
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader3(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	FLOAT _t = t * 36.f;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			HSLCOLOR hsl = RGBToHSL(rgbPixels);
			hsl.h = fmodf((DOUBLE)t / 8.f + (FLOAT)((INT)_t + x * y + (INT)_t) / 2000, 1.0);
			hsl.s = 1.f;
			rgbPixels = HSLToRGB(hsl);
			rgbPixels.rgb += hsl.h;
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader4(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x - sin(y) * 2.f;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbPixels.rgb = (rgbPixels.rgb * 2) % (RGB(255, 255, 255));
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader5(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x + cos(x) * 2.0f;
			v = y + (sin(t / ((FLOAT)15.0f) * M_PI) * (15.0f));

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbPixels.rgb += x & y + rgbPixels.rgbRed ^ rgbPixels.rgbGreen + rgbPixels.rgbBlue;
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader6(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	FLOAT _t = t * 36.f;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			HSLCOLOR hsl = RGBToHSL(rgbPixels);
			hsl.h = fmod((DOUBLE)t / 8.f + (FLOAT)((INT)_t + x + y | x - y + (INT)_t) / 2000, 1.0);
			rgbPixels = HSLToRGB(hsl);
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Payload1(
	INT t,
	INT w,
	INT h,
	HDC hdcScreen,
	HDC hdcMem
) {
	BitBlt(hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCCOPY);

	TRIVERTEX Vertex[3] = { 0 };
	GRADIENT_TRIANGLE gVertexTriangle = { 0 };

	Vertex[0].x = rand() % w;
	Vertex[0].y = rand() % h;
	Vertex[0].Red = RGB(rand() % 256, rand() % 256, rand() % 256);
	Vertex[0].Green = RGB(rand() % 256, rand() % 256, rand() % 256);
	Vertex[0].Blue = RGB(rand() % 256, rand() % 256, rand() % 256);
	Vertex[0].Alpha = 0;

	Vertex[1].x = rand() % w;
	Vertex[1].y = rand() % h;
	Vertex[1].Red = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[1].Green = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[1].Blue = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[1].Alpha = 0;

	Vertex[2].x = rand() % w;
	Vertex[2].y = rand() % h;
	Vertex[2].Red = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[2].Green = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[2].Blue = RGB(rand() % 256, rand() % 256, rand() % 256);;
	Vertex[2].Alpha = 0;

	gVertexTriangle.Vertex1 = 0;
	gVertexTriangle.Vertex2 = 1;
	gVertexTriangle.Vertex3 = 2;

	GradientFill(hdcMem, Vertex, 3, &gVertexTriangle, 1, GRADIENT_FILL_TRIANGLE);
}

VOID
WINAPI
Shader7(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	FLOAT _t = t * 30.f;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbPixels.rgbBlue = (INT)_t - (x + y) | (t * 3 + x) << 8;
			rgbPixels.rgbRed = t * 20 + RGB((BYTE)(t * 10) + x ^ y | y * x + (t * 10), x ^ y * x, (BYTE)(t * 10) + x ^ y + (t * 10));
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader8(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y + sin(t / (FLOAT)x * M_PI) * 32.f;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader9(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	FLOAT _t = t * 24.f;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x;
			v = y;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbPixels.rgbRed = (INT)_t + x & y;
			rgbPixels.rgbGreen = x ^ y + (INT)_t;
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}

VOID
WINAPI
Shader10(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
) {
	UINT u;
	UINT v;
	RGBQUAD rgbPixels;
	for (INT x = 0; x < w; x++) {
		for (INT y = 0; y < h; y++) {
			u = x + t * 10.f;
			v = y + t * 10.f;

			u %= w;
			v %= h;

			rgbPixels = rgbSrc[v * w + u];
			rgbDst[y * w + x] = rgbPixels;
		}
	}
}