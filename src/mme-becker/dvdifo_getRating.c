#include "mmeint.h"

extern char dvdifo_dvdvideo_enabled __asm__("d_08228078");
extern char dvdifo_dvdaudio_enabled __asm__("d_08228079");

int dvdifo_getRating(void *db, void *ops, int type)
{
    int rating = 0;

    if (type == 3 && dvdifo_dvdaudio_enabled)
        rating = 51;
    else if (type == 6 && dvdifo_dvdvideo_enabled)
        rating = 50;
    return rating;
}
