#include "../headers/CcoringCystem.h"

#define DR_MP3_IMPLEMENTATION
#include "../headers/dr_mp3.h"

float CorrectPitch(float original, float input)
{
    float bestPitch = input;
    float bestError = fabsf(1200.0f * log2f(input / original));
    float p = input;

    for (;;)
    {
        float next = p / 2.0f;
        float err = fabsf(1200.0f * log2f(next / original));

        if (err >= bestError)
            break;

        bestError = err;
        bestPitch = next;
        p = next;
    }

    p = input;

    for (;;)
    {
        float next = p * 2.0f;
        float err = fabsf(1200.0f * log2f(next / original));

        if (err >= bestError)
            break;

        bestError = err;
        bestPitch = next;
        p = next;
    }

    return bestPitch;
}

void Monofier(int16_t *output, const int16_t *input, drmp3_uint64 totalSamples)
{
    for (drmp3_uint64 i = 0; i < totalSamples; i++)
        output[i] = (int16_t)(((int32_t)input[i * 2] + (int32_t)input[i * 2 + 1]) / 2);
}

float CalculateRMS(const int16_t *audio, drmp3_uint64 postion)
{
    float sum = 0.0f;
    for (int i = 0; i < BUFFER_SZ; i++)
    {
        float sample = audio[postion + i] / 32768.0f;
        sum += sample * sample;
    }

    return sqrtf(sum / BUFFER_SZ);
}

float ScoreFrameError(float frame_error)
{
    if (frame_error < 25)
        return 100.0f;
    if (frame_error < 50)
        return 90.0f;
    if (frame_error < 100)
        return 75.0f;
    if (frame_error < 200)
        return 50.0f;
    if (frame_error < 400)
        return 20.0f;
    return 0.0f;
}

float CalculateAlignedError(const float *InputPitch, const float *OutPutPitch, int validFrames)
{
    float Error = 0.0f;
    for (int i = 0; i < validFrames; i++)
    {
        float bestError = 1000000.0f;
        for (int offset = -ALIGNING_OFFSET; offset <= ALIGNING_OFFSET; offset++)
        {
            int j = i + offset;
            if (j < 0 || j >= validFrames)
                continue;

            float err = fabsf(1200.0f * log2f(InputPitch[j] / OutPutPitch[i]));

            if (err < bestError)
                bestError = err;
        }
        Error += bestError;
    }
    return Error;
}

Score CalculateScore(const char *OrginalAudio, const char *InputAudio)
{
    Score score = {0};
    drmp3_config conf1;
    drmp3_config conf2;

    float total_error = 0.0f;
    float pitch_org;
    float pitch_inp;
    float frame_error = 0.0f;
    float frame_score;
    float total_score = 0.0f;

    drmp3_uint64 Org__totalSamples = 0;
    drmp3_uint64 Input__totalSamples = 0;

    Yin yin_org;
    Yin yin_inp;
    Yin_init(&yin_org, BUFFER_SZ, YIN_THRESOLD);
    Yin_init(&yin_inp, BUFFER_SZ, YIN_THRESOLD);

    drmp3_int16 *tmpOrg__audioData = drmp3_open_file_and_read_pcm_frames_s16(
        OrginalAudio,
        &conf1,
        &Org__totalSamples,
        NULL);

    drmp3_int16 *tmpInput__audioData = drmp3_open_file_and_read_pcm_frames_s16(
        InputAudio,
        &conf2,
        &Input__totalSamples,
        NULL);

    drmp3_int16 *Input__audioData = malloc(Input__totalSamples * sizeof(drmp3_int16));
    drmp3_int16 *Org__audioData = malloc(Org__totalSamples * sizeof(drmp3_int16));

    if (conf1.channels == 1)
        memcpy(Org__audioData, tmpOrg__audioData, Org__totalSamples * sizeof(int16_t));
    else
        Monofier(Org__audioData, tmpOrg__audioData, Org__totalSamples);

    if (conf2.channels == 1)
        memcpy(Input__audioData, tmpInput__audioData, Input__totalSamples * sizeof(int16_t));
    else
        Monofier(Input__audioData, tmpInput__audioData, Input__totalSamples);

    drmp3_uint64 minSamp;
    if (Org__totalSamples < Input__totalSamples) // take the smallest sample so we don't overflow
        minSamp = Org__totalSamples;
    else if (Org__totalSamples == Input__totalSamples)
        minSamp = Input__totalSamples;
    else
        minSamp = Input__totalSamples;

    size_t maxFrames = minSamp / HOP_SZ;
    float *orgPitchs = malloc(maxFrames * sizeof(float));
    float *inpPitchs = malloc(maxFrames * sizeof(float));
    float *orgRMS = malloc(maxFrames * sizeof(float));
    float *inpRMS = malloc(maxFrames * sizeof(float));
    int validFrames = 0;

    for (drmp3_uint64 pos = 0; pos + BUFFER_SZ < minSamp; pos += HOP_SZ)
    {

        pitch_org = Yin_getPitch(&yin_org, Org__audioData + pos);
        pitch_inp = Yin_getPitch(&yin_inp, Input__audioData + pos);
        if (pitch_org <= 0 || pitch_inp <= 0)
            continue;
        pitch_inp = CorrectPitch(pitch_org, pitch_inp);

        if (Yin_getProbability(&yin_org) < 0.7f || Yin_getProbability(&yin_inp) < 0.7f)
            continue;

        if (pitch_org < 60 || pitch_org > 1200)
            continue;

        if (pitch_inp < 60 || pitch_inp > 1200)
            continue;

        float tmp_org_rms = CalculateRMS(Org__audioData, pos);
        float tmp_inp_rms = CalculateRMS(Input__audioData, pos);

        orgPitchs[validFrames] = pitch_org;
        inpPitchs[validFrames] = pitch_inp;
        orgRMS[validFrames] = tmp_org_rms;
        inpRMS[validFrames] = tmp_inp_rms;

        validFrames++;

        frame_error = fabsf(1200.0f * log2f(pitch_inp / pitch_org)); // in cents

        total_error += frame_error;

        frame_score = ScoreFrameError(frame_error);

        total_score += frame_score;
        score.total_frames++;
    }

    float alignedError = CalculateAlignedError(inpPitchs, orgPitchs, validFrames);

    int missedFrames = 0;
    int singingFrames = 0;
    for (int i = 0; i < validFrames; i++)
    {
        if (orgRMS[i] > 0.02f)
        {
            singingFrames++;
            if (inpRMS[i] < orgRMS[i] * 0.3f)
                missedFrames++;
        }
    }

    score.silenceRatio = (float)missedFrames / singingFrames;

    if (score.total_frames > 0)
    {
        score.avgRawError = total_error / score.total_frames;
        score.avgAlignedError = alignedError / validFrames;

        score.pitchScore = 100.0f * expf(-score.avgAlignedError / 200.0f);
        float timingDiff = score.avgRawError - score.avgAlignedError;
        score.timingScore = 100.0f * expf(-timingDiff / 150.0f);

        score.final_score = score.pitchScore * 0.7f + score.timingScore * 0.3f - score.silenceRatio * 40.0f;
    }

    free(Org__audioData);
    free(Input__audioData);
    free(orgPitchs);
    free(inpPitchs);
    free(orgRMS);
    free(inpRMS);
    drmp3_free(tmpOrg__audioData, NULL);
    drmp3_free(tmpInput__audioData, NULL);

    return score;
}