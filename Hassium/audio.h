#pragma once
#include "hassium.h"

#define AUDIO_NUM 8

VOID
WINAPI
AudioPayloadThread(
	AUDIO_SEQUENCE_PARAMS pAudioSequences[AUDIO_NUM]
);

AUDIO_SEQUENCE AudioSequence1;
AUDIO_SEQUENCE AudioSequence2;
AUDIO_SEQUENCE AudioSequence3;
AUDIO_SEQUENCE AudioSequence4;
AUDIO_SEQUENCE AudioSequence5;
AUDIO_SEQUENCE AudioSequence6;
AUDIO_SEQUENCE AudioSequence7;
AUDIO_SEQUENCE AudioSequence8;