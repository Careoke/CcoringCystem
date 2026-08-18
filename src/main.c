#include "../headers/CcoringCystem.h"

#define ORG_AUDIO "out/2t.mp3"
#define INPUT_AUDIO "out/2test2.mp3"

int main()
{
    Score score = CalculateScore(ORG_AUDIO, INPUT_AUDIO);
    printf("Total Processed Frames: %llu\n", score.total_frames);
    printf("Average error: %.2f cents\n", score.avgRawError);
    printf("Average silence ratio: %.2f\n", score.silenceRatio);
    printf("Average aligned error: %.2f cents\n", score.avgAlignedError);
    printf("Final Singing Score: %.2f%%\n", score.final_score);
    return 0;
}