#include <stdio.h>

#include "videotest.h"

void printUsage(void)
{
    fprintf(stderr, "VideoTest  Version: 1.0\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "videotest [Options]\n");
    fprintf(stderr, "\n\nOptins:\n");
    fprintf(stderr, "-i                 initalizes GF display and capture unit\n");
    fprintf(stderr, "-v 0..n            set the video layer number\n");
    fprintf(stderr, "-l 0..1            enable/disable video layer\n");
    fprintf(stderr, "-g 0..1            enable/disable capture unit\n\n");
    fprintf(stderr, "-d x1,y1,x2,y2     set the size of the video viewport\n");
    fprintf(stderr, "                   e.g.x1=20,y2=20,x2=380,y2=220\n");
    fprintf(stderr, "-d xi1,yi1,xi2,yi2 set the size of the video input viewport\n");
    fprintf(stderr, "                   e.g.xi1=20,yi2=20,xi2=720,yi2=576\n");
    fprintf(stderr, "-d debug           set the size of the video viewport\n");
    fprintf(stderr, "                   via the stdin\n\n");
    fprintf(stderr, "-D 0..1            set display controller\n");
    fprintf(stderr, "-w                 wait for v-sync\n\n");
    fprintf(stderr, "-p 0..n            videoprocessor\n\n");
    fprintf(stderr, "-n NTSC,PAL        set norm/standard\n");
    fprintf(stderr, "-b -128..127       set Brightness\n");
    fprintf(stderr, "-c -128..127       set Contrast\n");
    fprintf(stderr, "-C -128..127       set ColorSaturation\n");
    fprintf(stderr, "-h -128..127       set Hue\n");
    fprintf(stderr, "-s 0..n            set Source of VP\n\n");
    fprintf(stderr, "-m BOB,WEAVE,      set bob or weave mode\n\n");
    fprintf(stderr, "   ODD_ONLY        \n\n");
    fprintf(stderr, "-u                 force update call\n");
    fprintf(stderr, "-S                 get Status\n");
    fprintf(stderr, "-x                 scan inputs\n");
    fprintf(stderr, "-t                 testprogamm (ramps,...)\n");
    fprintf(stderr, "-f                 fade video in/out\n\n");
    fprintf(stderr, "-T <seconds>       Show video for a certain time, then disable video\n");
    fprintf(stderr, "\n");
}
