#pragma once
#include "hassium.h"

typedef union
{
	COLORREF rgb;
	struct
	{
		BYTE rgbRed;
		BYTE rgbBlue;
		BYTE rgbGreen;
		BYTE rgbReserved;
	};
} RGBQUAD, *PRGBQUAD;

typedef struct
{
	FLOAT h;
	FLOAT s;
	FLOAT l;
} HSLCOLOR;

typedef VOID(WINAPI SHADER)(
	INT t,
	INT w,
	INT h,
	HDC hdcMem,
	HBITMAP hbm,
	PRGBQUAD rgbSrc,
	PRGBQUAD rgbDst
	);

typedef VOID(WINAPI PAYLOAD)(
	INT t,
	INT w,
	INT h,
	HDC hdcScreen,
	HDC hdcMem
	);

typedef VOID(WINAPI AUDIO_SEQUENCE)(
	INT nSamplesPerSec, 
	INT nSampleCount, 
	PSHORT psSamples
	), * PAUDIO_SEQUENCE;

typedef struct tagAUDIO_SEQUENCE_PARAMS {
	INT nSamplesPerSec;
	INT nSampleCount;
	PAUDIO_SEQUENCE pAudioSequence;
} AUDIO_SEQUENCE_PARAMS, * PAUDIO_SEQUENCE_PARAMS;