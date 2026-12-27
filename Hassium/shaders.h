#pragma once
#include "hassium.h"

static FLOAT pfSinVals[4096];
#define PI 3.1415f
#define SquareWave(t, freq, sampleCount) (((BYTE)(2.f * (FLOAT)(freq) * ((t) / (FLOAT)(sampleCount))) % 2) == 0 ? 1.f : -1.f)
#define TriangleWave(t, freq, sampleCount) (4.f * ( FLOAT )fabs(((FLOAT)(t) / ((FLOAT)(sampleCount) / (FLOAT)(freq))) - floor(((FLOAT)(t) / ((FLOAT)(sampleCount) / (FLOAT)(freq)))) - .5f) - 1.f)
#define SawtoothWave(t, freq, sampleCount) (fmod(((FLOAT)(t) / (FLOAT)(sampleCount)), (1.f / (FLOAT)(freq))) * (FLOAT)(freq) * 2.f - 1.f)

VOID
WINAPI
ExecuteGdiShader(
	HDC hdcScreen,
	INT nWidth,
	INT nHeight,
	SHADER HassiumShader,
	PAYLOAD HassiumPayload,
	DWORD dwTime
);

SHADER Shader1;
SHADER Shader2;
SHADER Shader3;
SHADER Shader4;
SHADER Shader5;
SHADER Shader6;
SHADER Shader7;
SHADER Shader8;
SHADER Shader9;
SHADER Shader10;
SHADER Payload1;