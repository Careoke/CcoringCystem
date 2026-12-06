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

/**
 * @brief a enum that holds different scores to calculate the main score and the main score
 *
 * @var total numbers of audio frames that is processed
 *
 * @var Average raw error without any modification to the pitches
 *
 * @var Average error when the pitches are Aligned a bit ahead or behind
 *
 * @var Ratio for frame that are silence (only the input is silence not the orignal music)
 *
 * @var How acurate the pitch is compared to the orginal
 *
 * @var Score for how correct the user(input) timing was compared to the orginal
 *
 * @var the final score which is 70% of the pitchScore, 30% of timing
 */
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

/**
 * @brief Adjusts the input pitch to the octave closest to the original pitch
 *
 * @parm original pitch
 *
 * @param input pitch
 *
 * @return The octave adjusted input pitch with the smallest error relative to the original pitch
 */
float CorrectPitch(float original, float input);
/**
 * @brief turns Stereo to mono audio
 *
 * @param output buffer where the converted mono samples are stored
 *
 * @param input stereo input samples
 *
 * @param totalSamples Number of mono samples to generate.
 */
void Monofier(int16_t *output, const int16_t *input, drmp3_uint64 totalSamples);
/**
 * @brief Calculates the RMS (Root Mean Square) amplitude of an audio framee
 *
 * @param audio Input audio samples
 *
 * @param position of starting sample position of the frame
 *
 * @return The RMS amplitude of the audio frame
 */
float CalculateRMS(const int16_t *audio, drmp3_uint64 postion);
/**
 * @brief Converts a pitch error (in cents) into a frame score
 *
 * @param frame_error Pitch error in cents
 *
 * @return The score for the given frame, ranging from 0 to 100
 */
float ScoreFrameError(float frame_error);
/**
 * @brief Calculates the total pitch error after aligning the input pitch
 *
 * @warning Seek upto ALIGNING_OFFSET, the higher the value is lower the error is
 *
 * @param InputPitch Array containing the input pitch values
 *
 * @param OutPutPitch Array containing the output pitch values
 *
 * @param validFrames Number of valid pitch frames in both arrays
 *
 *  @return The total aligned pitch error in cents.
 */
float CalculateAlignedError(const float *InputPitch, const float *OutPutPitch, int validFrames);
/**
 * @brief Calculates the score of how simillar two songs are
 *
 * @param OrginalAudio Path of orginal audio
 *
 * @param InputAudio Path of input(user recoreded song) audio
 *
 * @return The total score in `Score`
 */
Score CalculateScore(const char *OrginalAudio, const char *InputAudio);

#endif // !CCORINGCYSTEM_H
