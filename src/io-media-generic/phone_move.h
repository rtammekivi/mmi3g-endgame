#ifndef PHONE_MOVE_H
#define PHONE_MOVE_H

enum { PHONE_SAME, PHONE_SKIP, PHONE_SEEK };
enum { PHONE_TRACK_START_MS = 1000, PHONE_TRACK_END_MS = 3000, PHONE_SEEK_MS = 2000, PHONE_KEY_MS = 2000 };

static __inline__ int phone_move(int from, int to, int duration)
{
    if (duration <= 0 || to < 0)
        return PHONE_SAME;
    if (to < PHONE_TRACK_START_MS && from > PHONE_TRACK_START_MS)
        return duration - from > PHONE_TRACK_END_MS ? PHONE_SKIP : PHONE_SAME;
    return to - from > PHONE_SEEK_MS || from - to > PHONE_SEEK_MS ? PHONE_SEEK : PHONE_SAME;
}

#endif
