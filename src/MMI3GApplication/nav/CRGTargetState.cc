/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSignPosts.h"

struct STargetState {
    int m_0;
    int m_kind;
    short m_count;
    int m_distance;
    int m_region;
    char m_isKept;
    unsigned char m_isReached;
};

struct CRGTargetState {
    STargetState *m_state;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zielstatus[] __asm__("s_0946741c");
extern const char sZmeterLdGebietS[] __asm__("s_09467428");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int regionNames() __asm__("FUN_0829b4a0");
const char *regionName(int names, int region) __asm__("FUN_0829b57c");
int perSpeed(int metres, int factor) __asm__("FUN_082afa74");
int metres(int value) __asm__("FUN_082afa34");
int distanceTo(int route, int position, int tolerance) __asm__("FUN_08298d5c");
int setTargetDistance(int route, int distance) __asm__("FUN_082984c0");

void traceTarget(CRGTargetState *self, const char *name) __asm__("FUN_082c1f50");
void setTargetDistances(CRGTargetState *self) __asm__("FUN_082c202c");
void checkTargetReached(CRGTargetState *self, int route, int position) __asm__("FUN_082c22ec");

void traceTarget(CRGTargetState *self, const char *name)
{
    if (!name)
        name = zielstatus;
    rgTrace(s_infoTrace, sZmeterLdGebietS, name, self->m_state->m_distance, regionName(regionNames(), self->m_state->m_region));
}

void setTargetDistances(CRGTargetState *self)
{
    switch (self->m_state->m_kind) {
    case -3:
    case -2:
    case -1:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        self->m_state->m_distance = 0;
        self->m_state->m_region = 0;
        break;
    case 11:
        if (!self->m_state->m_isKept) {
            self->m_state->m_distance = 0;
            self->m_state->m_region = 0;
        }
        break;
    case 7:
        self->m_state->m_distance = perSpeed(1, 1);
        self->m_state->m_region = 2;
        break;
    case 8:
        self->m_state->m_distance = metres(300);
        self->m_state->m_region = 2;
        break;
    case 9:
        self->m_state->m_distance = metres(500);
        self->m_state->m_region = 2;
        break;
    case 10:
        if (self->m_state->m_count <= 1) {
            self->m_state->m_distance = 0;
            self->m_state->m_region = 0;
        } else {
            self->m_state->m_distance = metres(100);
            self->m_state->m_region = 2;
        }
        break;
    }
}

void checkTargetReached(CRGTargetState *self, int route, int position)
{
    if (self->m_state->m_region)
        self->m_state->m_isReached = 1;
    else {
        switch (self->m_state->m_kind) {
        case 6:
        case 12:
        case 13:
            self->m_state->m_isReached = 1;
            break;
        default:
            if (self->m_state->m_count > 1)
                self->m_state->m_isReached = 1;
            else {
                int distance = distanceTo(route, position, 50);
                self->m_state->m_isReached = 1;
                setTargetDistance(route, distance);
            }
        }
    }
}
