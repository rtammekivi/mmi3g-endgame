#ifndef LWTPOSITION_H
#define LWTPOSITION_H

struct SLwtPosition {
    int m_x;
    int m_y;
    int m_segment;
};

enum { LwtFormatStored = 3, LwtFormatSDS = 5, LwtPositionTimeout = 50 };

extern const SLwtPosition lwtNoPosition __asm__("d_0943586c");

int convertCoordinates(int from, int x, int y, int to, int *convertedX, int *convertedY) __asm__("FUN_08e81000");
int readCurrentPosition(int *segment, SLwtPosition *position, const char *caller, int timeout) __asm__("FUN_08eabf00");
int initScale(SLwtPosition *position) __asm__("FUN_0827c314");
void measureDistance(const SLwtPosition *from, const SLwtPosition *to, unsigned *distance, short *direction) __asm__("FUN_0827c708");
int getWidth(const SLwtPosition *first, const SLwtPosition *second) __asm__("FUN_0827c450");
int getHeight(const SLwtPosition *first, const SLwtPosition *second) __asm__("FUN_0827c670");

static inline unsigned char getLwtDirection(int angle)
{
    return (angle * 256 + 69300) / 360;
}

#endif
