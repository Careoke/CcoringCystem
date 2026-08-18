#ifndef CCORINGCYSTEM_H
#define CCORINGCYSTEM_H

#include <stdio.h>
#include <math.h>
#include "Yin.h"
#include "dr_mp3.h"

#define BUFFER_SZ 2048
#define HOP_SZ 441
#define YIN_THRESOLD 0.15
#define ALIGNING_OFFSET 5

typedef struct Score
{
    drmp3_uint64 total_frames;
    float avgRawError;
    float avgAlignedError;
    float silenceRatio;
    float pitchScore;
    float timingScore;
    float final_score;
} Score;

float CorrectPitch(float original, float input);
void Monofier(int16_t *output, const int16_t *input, drmp3_uint64 totalSamples);
float CalculateRMS(const int16_t *audio, drmp3_uint64 postion);
float ScoreFrameError(float frame_error);
float CalculateAlignedError(float *InputPitch, float *OutPutPitch, int validFrames);
Score CalculateScore(char *OrginalAudio, char *InputAudio);

#endif // !CCORINGCYSTEM_H
