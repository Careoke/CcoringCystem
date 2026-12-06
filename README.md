# CcoringCytem - Comapre how well the song is sang with C

A small and simple C library that compares a user's singing to the original song (both MP3) and gives a score for pitch, timing, and silence.

## How it works
 
1. Decode both MP3s to raw audio (if the audio is not mono, mix stereo down to mono).
2. Cut the audio into [46 ms](./headers/CcoringCystem.h#L9) slices, moving forward [10 ms](./headers/CcoringCystem.h#L10) each step.
3. Find the pitch of each slice with the YIN algorithm. Slices with no clear note are skipped.
4. Fix octave differences, so a woman singing a man's song an octave higher is not penalised.
5. Measure how far the user's pitch is from the original in **cents** (100 cents = 1 piano key).
6. Combine pitch, timing, and silence into a final score.

## Usage

```c
#include <stdio.h>
#include "../headers/CcoringCystem.h"

int main()
{
    Score s = CalculateScore("original.mp3", "user.mp3");
    printf("Final score: %.1f\n", s.final_score);
    return 0;
}
```

## Building

Compile it yourself;

```bash
gcc -O2 main.c src/scoring.c src/Yin.c -o scorer -lm
```

Or build the included [example](./src/example.c) with make. The compiled program is placed in `out/`:

```bash
make build
```

## Score fields
 
| Field | Meaning |
|---|---|
| `total_frames` | How many slices were compared |
| `avgRawError` | Average pitch error in cents, compared slice for slice |
| `avgAlignedError` | Average pitch error in cents, allowing a small timing shift |
| `silenceRatio` | Fraction of the singing parts where the user was too quiet (0 to 1) |
| `pitchScore` | 0 to 100, from `avgAlignedError` |
| `timingScore` | 0 to 100, from the gap between raw and aligned error |
| `final_score` | `0.7 * pitchScore + 0.3 * timingScore - 40 * silenceRatio` |

## Useful resources
1. Pitch Detection - https://cagnazzo.wp.imt.fr/files/2013/05/2002_JASA_YIN.pdf
2. Scoring System Based on Pitch Detection - https://hajim.rochester.edu/ece/sites/zduan/teaching/ece477/projects/2014/Minhao_Zhang_ReportFinal.pdf
3. What is Cent? - https://en.wikipedia.org/wiki/Cent_(music)
4. RMS to average a wave - https://en.wikipedia.org/wiki/Root_mean_square

## License

This Project uses [MIT License](./LICENSE).