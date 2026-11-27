#define gracenote_enabled (*(char *)0x082281d4)

int gracenote_getRating(void *db, void *mss, int type)
{
    int rating = 0;

    if (gracenote_enabled == 1 && type == 1)
        rating = 70;
    return rating;
}
