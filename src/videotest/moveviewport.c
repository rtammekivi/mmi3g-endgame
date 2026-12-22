#include <stdlib.h>
#include <time.h>

#include "videotest.h"

void moveViewport(void)
{
    struct timespec now;
    int targetX1 = 0;
    int targetY1 = 0;
    int targetX2 = displayWidth;
    int targetY2 = displayHeight;
    int x1 = 0;
    int y1 = 0;
    int x2 = displayWidth;
    int y2 = displayHeight;

    for (;;) {
        while (targetX1 != x1 || targetY1 != y1 || targetX2 != x2 || targetY2 != y2) {
            outputViewport.x = x1;
            outputViewport.y = y1;
            outputViewport.w = x2;
            outputViewport.h = y2;
            setOutputViewport(outputViewport, 0);
            if (targetX1 < x1)
                x1--;
            else if (targetX1 > x1)
                x1++;
            if (targetY1 < y1)
                y1--;
            else if (targetY1 > y1)
                y1++;
            if (targetX2 < x2)
                x2--;
            else if (targetX2 > x2)
                x2++;
            if (targetY2 < y2)
                y2--;
            else if (targetY2 > y2)
                y2++;
        }
        x1 = targetX1;
        y1 = targetY1;
        x2 = targetX2;
        y2 = targetY2;
        if (clock_gettime(CLOCK_REALTIME, &now) != 0)
            srand(123456789);
        else
            srand(now.tv_sec);
        do {
            targetX1 = rand() % displayWidth;
            targetX2 = rand() % displayWidth;
        } while (targetX1 + 5 > targetX2);
        do {
            targetY1 = rand() % displayHeight;
            targetY2 = rand() % displayHeight;
        } while (targetY1 + 5 > targetY2);
    }
}
