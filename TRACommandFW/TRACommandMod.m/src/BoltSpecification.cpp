#include "BoltSpecification.h"

const BoltSpecification * GetBoltSpecifications(int & count)
{
    static const BoltSpecification specifications[] =
    {
        {"M5",  0.8, {16, 22, 35}, 5.48, 4.52, 3.875, 3.125, 8, 7.64},
        {"M6",  1.0, {18, 24, 37}, 6.48, 5.52, 4.375, 3.625, 10, 9.64},
        {"M8",  1.25,{22, 28, 41}, 8.58, 7.42, 5.675, 4.925, 13, 12.57},
        {"M10", 1.5, {26, 32, 45}, 10.58, 9.42, 6.85, 5.95, 16, 15.57},
        {"M12", 1.75,{30, 36, 49}, 12.70,11.30, 7.95, 7.05, 18, 17.57},
        {"M14", 2.0, {34, 40, 53}, 14.70,13.30, 9.25, 8.35, 21, 20.16},
        {"M16", 2.0, {38, 44, 57}, 16.70,15.30,10.75, 9.25, 24, 23.16},
        {"M18", 2.5, {42, 48, 61}, 18.70,17.30,12.40,10.60, 27, 26.16},
        {"M20", 2.5, {46, 52, 65}, 20.84,19.16,13.40,11.60, 30, 29.16},
        {"M22", 2.5, {50, 56, 69}, 22.84,21.16,14.90,13.10, 34, 33},
        {"M24", 3.0, {54, 60, 73}, 24.84,23.16,15.90,14.10, 36, 35},
        {"M27", 3.0, {60, 66, 79}, 27.84,26.16,17.90,16.10, 41, 40},
        {"M30", 3.5, {66, 72, 85}, 30.84,29.16,19.75,17.65, 46, 45},
        {"M33", 3.5, {-1, 78, 91}, 34.00,32.00,22.05,19.95, 50, 49},
        {"M36", 4.0, {-1, 84, 97}, 37.00,35.00,23.55,21.45, 55, 53.8},
        {"M39", 4.0, {-1, 90,103}, 40.00,38.00,26.05,23.95, 60, 58.8},
        {"M42", 4.5, {-1, 96,109}, 43.00,41.00,27.05,24.95, 65, 63.1},
        {"M45", 4.5, {-1,102,115}, 46.00,44.00,29.05,26.95, 70, 68.1},
        {"M48", 5.0, {-1,108,121}, 49.00,47.00,31.05,28.95, 75, 73.1},
        {"M52", 5.0, {-1,116,129}, 53.20,50.80,34.25,31.75, 80, 78.1},
        {"M56", 5.5, {-1, -1,137}, 57.20,54.80,36.25,33.75, 85, 82.8},
        {"M60", 5.5, {-1, -1,145}, 61.20,58.80,39.25,37.80, 90, 87.8},
        {"M64", 6.0, {-1, -1,153}, 65.20,62.80,41.25,38.75, 95, 92.8}
    };

    count = sizeof(specifications) / sizeof(specifications[0]);
    return specifications;
}

int GetBoltLengthBand(double length)
{
    if (length <= 125.0)
        return 0;
    if (length < 200.0)
        return 1;
    return 2;
}

int ResolveBoltThreadLength(const BoltSpecification & bolt, int requestedBand)
{
    int bestBand = -1;
    int bestDistance = 4;
    int band;

    for (band = 0; band < 3; ++band)
    {
        if (bolt.threadLength[band] > 0.0)
        {
            int distance = band - requestedBand;
            if (distance < 0)
                distance = -distance;

            // Iterating from the lower band upward makes a tie prefer the lower band.
            if (distance < bestDistance)
            {
                bestDistance = distance;
                bestBand = band;
            }
        }
    }

    return bestBand;
}
