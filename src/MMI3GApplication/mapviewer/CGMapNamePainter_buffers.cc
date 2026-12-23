/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapName.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct SGMapNameGeoPoint {
    int m_x;
    int m_y;
    int m_z;
    int m_w;
};

extern unsigned lineBufferSize __asm__("d_09a5f2f4");
extern SGMapNamePoint *linePositions __asm__("d_09a5f2f8");
extern SGMapNameGeoPoint *lineGeoPoints __asm__("d_09a5f2fc");

void allocateLineBuffers(unsigned count) __asm__("FUN_092a2024");

void allocateLineBuffers(unsigned count)
{
    if (!lineGeoPoints)
        count = 200;
    if (count > lineBufferSize) {
        SGMapNameGeoPoint *points = new SGMapNameGeoPoint[count];
        SGMapNamePoint *positions = new SGMapNamePoint[count];
        if (((positions != 0) & (points != 0)) != 0) {
            if (lineGeoPoints)
                delete[] lineGeoPoints;
            if (linePositions)
                delete[] linePositions;
            lineGeoPoints = points;
            linePositions = positions;
            lineBufferSize = count;
        } else {
            if (positions)
                delete[] positions;
            if (points)
                delete[] points;
        }
    }
}

void projectLine(CGMapNameContext *view, int *count) __asm__("FUN_09295a80");

void projectLine(CGMapNameContext *view, int *count)
{
    if (*count > 0) {
        int projected = 0;
        SGMapNamePoint *position = linePositions;
        SGMapNameGeoPoint *point = lineGeoPoints;
        SGMapNameGeoPoint *last = point - 1;
        for (; *count; --*count) {
            position->m_x = point->m_x;
            position->m_y = point->m_y;
            view->toDisplay(*position);
            if (!projected || position[0].m_x != position[-1].m_x || position[0].m_y != position[-1].m_y) {
                position++;
                last++;
                projected++;
            } else {
                memcpy(last, point, sizeof(*point));
            }
            point++;
        }
        *count = projected;
    }
}

struct SGMapLineLetterState {
    int m_isUsed;
    int m_isFixed;
};

int hasFreeLetter(const SGMapLineLetterState *states, int count) __asm__("FUN_0929aa34");

int hasFreeLetter(const SGMapLineLetterState *states, int count)
{
    int isFound = 0;
    if (states) {
        while (--count >= 0) {
            if (states[count].m_isUsed)
                isFound = isFound || !states[count].m_isFixed;
        }
    }
    return isFound;
}
