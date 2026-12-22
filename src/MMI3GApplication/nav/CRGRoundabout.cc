/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c __movstrSI12_i4=0x0804d180 _ZN6SPointC1Ev=0x082c30d4 _ZN5SSpanC1EPK6SPointi=0x082c44b4 memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct SPoint {
    SPoint();
    SPoint(const SPoint &other);
    int m_x;
    int m_y;
    int m_8;
};

struct SSpan {
    SSpan(const SPoint *point, int length);
    int m_0[6];
};

struct SRoundaboutExit {
    char m_0[172];
    SPoint m_point;
    char m_b8[1];
    char m_b9;
    char m_ba[4];
    char m_be;
    char m_bf[357];
    SSpan m_span;
};

struct CRGRoundabout {
    char m_0[4];
    char m_points[1220];
    char m_ways[4];
};


extern int s_debugTrace[] __asm__("d_09cb7b34");

extern const char uKreiselRefpktFromD[] __asm__("s_0947badc");
extern const char uKreiselRefpktKvDLu[] __asm__("s_0947baf8");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
unsigned int pointCount(const CRGRoundabout *self) __asm__("FUN_082edeb4");
const int *wayAt(void *ways, unsigned int index) __asm__("FUN_082ede4c");
void clearPoints(void *points) __asm__("FUN_082ede72");
void clearWays(void *ways) __asm__("FUN_082ede88");
const SPoint *pointAt(void *points, unsigned int index) __asm__("FUN_082edf5c");
void clearPoint(SPoint *point) __asm__("FUN_082c312c");
void findCenter(CRGRoundabout *self, SPoint *point, int *length) __asm__("FUN_082ee720");
int isPointEmpty(const SPoint *point) __asm__("FUN_082990e0");

void resetRoundabout(CRGRoundabout *const self, SRoundaboutExit *maneuver, int from) __asm__("FUN_082edecc");
void averagePoint(CRGRoundabout *const self, SPoint *point) __asm__("FUN_082ee484");
void setRoundaboutPoint(CRGRoundabout *self, SRoundaboutExit *const maneuver) __asm__("FUN_082ee798");

void resetRoundabout(CRGRoundabout *const self, SRoundaboutExit *maneuver, int from)
{
    rgTrace(s_debugTrace, uKreiselRefpktFromD, from);
    for (unsigned int i = 0; i < pointCount(self); i++)
        rgTrace(s_debugTrace, uKreiselRefpktKvDLu, i, *wayAt(self->m_ways, i));
    maneuver->m_b9 = 0;
    maneuver->m_be = 0;
    clearPoints(self->m_points);
    clearWays(self->m_ways);
}

void averagePoint(CRGRoundabout *const self, SPoint *point)
{
    if (pointCount(self)) {
        *point = *pointAt(self->m_points, 0);
        int x = 0;
        int y = 0;
        for (unsigned int i = 0; i < pointCount(self); i++) {
            x += pointAt(self->m_points, i)->m_x - point->m_x;
            y += pointAt(self->m_points, i)->m_y - point->m_y;
        }
        x /= (int)pointCount(self);
        y /= (int)pointCount(self);
        point->m_x += x;
        point->m_y += y;
    } else
        clearPoint(point);
}

void setRoundaboutPoint(CRGRoundabout *self, SRoundaboutExit *const maneuver)
{
    if (pointCount(self)) {
        SPoint point;
        int length;
        findCenter(self, &point, &length);
        if (!isPointEmpty(&point)) {
            maneuver->m_point = point;
            SSpan *target = &maneuver->m_span;
            SSpan span(&point, length);
            memcpy(target, &span, 24);
        }
    }
}
