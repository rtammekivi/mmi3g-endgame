#ifndef NDR_CGPSSTATE_H
#define NDR_CGPSSTATE_H

struct CGpsData;

class CGpsState {
public:
    CGpsState();
    int nmea(const char *buf, CGpsData *out, unsigned short len) __asm__("FUN_08052180");
    int ubx(const void *msg, CGpsData *out, int flags) __asm__("FUN_080800f8");
    char mData[0x204];
};

#endif
