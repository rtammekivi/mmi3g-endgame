#include <stdio.h>
#include <unistd.h>

#include "videotest.h"

void rampParameter(int command)
{
    Parameter parameter;
    int update = 0;
    int length = 0;
    int i;
    int j;

    parameter.processor = processorIndex;
    for (i = -128; i <= 127; i++) {
        parameter.value = i;
        devctlVideoCtrl(command, &parameter, sizeof(parameter));
        devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update));
        for (j = 0; j < length; j++)
            printf("\b");
        length = printf("%d", i);
        fflush(stdout);
        delay(20);
    }
    parameter.value = 0;
    devctlVideoCtrl(command, &parameter, sizeof(parameter));
    devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update));
}

void testRamps(void)
{
    printf("ramps on video processor %d\n", processorIndex);
    printf("\nbrightness (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_BRIGHTNESS);
    printf("\nsaturation (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_SATURATION);
    printf("\ncontrast (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_CONTRAST);
    printf("\nhue (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_HUE);
}
