#include <stdio.h>
#include "../headers/CcoringCystem.h"

int main(int argc, char *argv[])
{
    if (argc >= 3)
    {
        Score score = CalculateScore(argv[1], argv[2]);

        printf("Total Processed Frames: %llu\n", score.total_frames);
        printf("Average error: %.2f cents\n", score.avgRawError);
        printf("Average silence ratio: %.2f\n", score.silenceRatio);
        printf("Average aligned error: %.2f cents\n", score.avgAlignedError);
        printf("Final Singing Score: %.2f%%\n", score.final_score);
    }
    else
    {
        printf("Usage: ./main orginal.mp3 user.mp3\n");
    }
    return 0;
}