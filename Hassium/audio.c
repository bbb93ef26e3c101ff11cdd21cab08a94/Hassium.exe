#include "hassium.h"
/* thanks wipet*/
VOID 
WINAPI
ExecuteAudioSequence(
	INT nSamplesPerSec, 
	INT nSampleCount, 
	AUDIO_SEQUENCE pAudioSequence
) {
	HANDLE hHeap = GetProcessHeap();
	PSHORT psSamples = (PSHORT)HeapAlloc(hHeap, 0, nSampleCount * 2);
	WAVEFORMATEX waveFormat = { WAVE_FORMAT_PCM, 1, nSamplesPerSec, nSamplesPerSec * 2, 2, 16, 0 };
	WAVEHDR waveHdr = { (PCHAR)psSamples, nSampleCount * 2, 0, 0, 0, 0, NULL, 0 };
	HWAVEOUT hWaveOut;
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &waveFormat, 0, 0, 0);
	pAudioSequence(nSamplesPerSec, nSampleCount, psSamples);
	waveOutPrepareHeader(hWaveOut, &waveHdr, sizeof(waveHdr));
	waveOutWrite(hWaveOut, &waveHdr, sizeof(waveHdr));
	Sleep(nSampleCount * 1000 / nSamplesPerSec);

	while (!(waveHdr.dwFlags & WHDR_DONE)) {
		Sleep(1);
	}

	waveOutReset(hWaveOut);
	waveOutUnprepareHeader(hWaveOut, &waveHdr, sizeof(waveHdr));
	HeapFree(hHeap, 0, psSamples);
}

VOID 
WINAPI
ExecuteAudioSequenceParams(
	PAUDIO_SEQUENCE_PARAMS pAudioParams
) {
	ExecuteAudioSequence(pAudioParams->nSamplesPerSec, pAudioParams->nSampleCount, (AUDIO_SEQUENCE*)pAudioParams->pAudioSequence);
}

VOID 
WINAPI
AudioPayloadThread(
	AUDIO_SEQUENCE_PARAMS pAudioSequences[AUDIO_NUM]
) {
	for (;;) {
		for (INT i = 0; i < AUDIO_NUM; i++) {
			ExecuteAudioSequenceParams(&pAudioSequences[i]);
		}
	}
}

VOID 
WINAPI
AudioSequence1(
	INT	nSamplesPerSec, 
	INT nSampleCount, 
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		psSamples[t] = (SHORT)(TriangleWave(__rdtsc() % 256, 44100, nSampleCount) * (FLOAT)SHRT_MAX * .3f) ^
			((SHORT)(TriangleWave(t * 5, t % 44100, nSampleCount) * (FLOAT)SHRT_MAX * .6f) >> 16);
	}
}

VOID
WINAPI
AudioSequence2(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		INT nFreq = (INT)(abs((FLOAT)t / (234.f - t / (nSampleCount * 70.f - (t & t >> t * 25)))) * 10.f + 5200.f);
		psSamples[t] = (SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * .1f) +
			(SHORT)(SquareWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MIN * .9f) -
			(SHORT)(sqrt(nFreq) * (FLOAT)40.f);
	}
}

VOID
WINAPI
AudioSequence3(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		psSamples[t] = (SHORT)(TriangleWave(t, 700, nSampleCount) * (FLOAT)SHRT_MAX * 1000.f) +
			(SHORT)(SquareWave(t, t + 900, nSampleCount) * (FLOAT)SHRT_MIN * 1.90f);
	}
}

VOID
WINAPI
AudioSequence4(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		INT nFreq = (INT)(sqrt((FLOAT)t / (20000.f - t / (nSampleCount - (t & 256) * sinf(t) * 500.f))) * 18.f + 57.f);
		psSamples[t] = (SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * .1f) +
			(SHORT)(SquareWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MIN * .2f) *
			(SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * .8f) &
			(SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MIN * .9f);
	}
}

VOID
WINAPI
AudioSequence5(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		INT nFreq = (INT)(floor((FLOAT)t / (90.f - t / (nSampleCount - (t & 512) * tanf(t % 30) * 50.f))) * 180.f + 57.f);
		psSamples[t] = (SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * .10f) +
			(SHORT)(SquareWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MIN * .200f) *
			(SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * 7.8f);
	}
}

VOID
WINAPI
AudioSequence6(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	for (INT t = 0; t < nSampleCount; t++)
	{
		INT nFreq = (INT)(tan((FLOAT)t / (t / (nSampleCount - (t  * 500) * abs(t * 30) * 59.f))) * 180.f + 57.f);
		psSamples[t] = (SHORT)(TriangleWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MAX * .10f) +
			(SHORT)(SquareWave(t, nFreq, nSampleCount) * (FLOAT)SHRT_MIN * .200f);
	}
}

VOID
WINAPI
AudioSequence7(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	INT nCubeRoot = (INT)cbrtf((FLOAT)nSampleCount) + 1;
	for (INT z = 0; z < nCubeRoot; z++)
	{
		for (INT y = 0; y < nCubeRoot; y++)
		{
			for (INT x = 0; x < nCubeRoot; x++)
			{
				INT nIndex = z * nCubeRoot * nCubeRoot + y * nCubeRoot + x;
				if (nIndex >= nSampleCount)
					continue;

				INT nFreq = (INT)((FLOAT)(y ^ z ^ x) * cos((FLOAT)(z * y * x) / 100.f));
				psSamples[nIndex] =
					(SHORT)(SawtoothWave(x | z, (150 - (nFreq % 200) / 4) + 800, nSamplesPerSec) * (FLOAT)SHRT_MAX * .3f) +
					(SHORT)(TriangleWave((FLOAT)(x & y & z) + (SquareWave(x + y, nFreq % 80, nSamplesPerSec) * nSamplesPerSec),
						(nFreq % 5900) / 1 + 50, nSamplesPerSec) * (FLOAT)SHRT_MAX * 7.3f);
			}
		}
	}
}

VOID
WINAPI
AudioSequence8(
	INT	nSamplesPerSec,
	INT nSampleCount,
	PSHORT psSamples
) {
	INT nCubeRoot = (INT)cbrtf((FLOAT)nSampleCount) + 1;
	for (INT z = 0; z < nCubeRoot; z++)
	{
		for (INT y = 0; y < nCubeRoot; y++)
		{
			for (INT x = 0; x < nCubeRoot; x++)
			{
				INT nIndex = z * nCubeRoot * nCubeRoot + y * nCubeRoot + x;
				if (nIndex >= nSampleCount)
					continue;

				INT nFreq = (INT)((FLOAT)(y ^ z ^ x) * cos((FLOAT)(z * y * x) / 100.f));
				psSamples[nIndex] =
					(SHORT)(SawtoothWave(x | z, (150 - (nFreq % 200) / 4) + 800, nSamplesPerSec) * (FLOAT)SHRT_MAX * .3f) +
					(SHORT)(TriangleWave((FLOAT)(x & y & z) + (SquareWave(x + y, nFreq % 80, nSamplesPerSec) * nSamplesPerSec),
						(nFreq % 5900) / 1 + 50, nSamplesPerSec) * (FLOAT)SHRT_MAX * 7.3f);
			}
		}
	}
}
