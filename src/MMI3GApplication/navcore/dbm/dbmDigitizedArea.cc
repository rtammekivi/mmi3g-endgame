/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmTrace.h"

enum { NO_FE = -1, CLOSED_FE = -2, WHOLE_DATABASE = 1, STRIPPED_DATABASE = 3 };

extern short s_areaFe __asm__("d_09a5bec8");
extern int s_areaPart __asm__("d_09a5bec4");
extern int s_areaType __asm__("d_09a5bec0");
extern const char s_illegalFe[] __asm__("s_09897660");

int strippedParts() __asm__("FUN_08f4a7ec");
int requestedPart(int *part, int disc) __asm__("FUN_08eb1928");
void putArea(int fe, int part, int type) __asm__("FUN_08ec1e9c");
void signalLoadedArea() __asm__("FUN_08ec20a0");
void readArea(short *fe, int *part, int *type) __asm__("FUN_08ec1d3c");
int isInsideArea(int fe, int part, int type) __asm__("FUN_08ec1d94");

void readArea(short *fe, int *part, int *type)
{
    enterNav();
    if (fe)
        *fe = s_areaFe;
    if (part)
        *part = s_areaPart;
    if (type)
        *type = s_areaType;
    leaveNav();
}

static inline int isInsideType(int type)
{
    switch (type) {
    case WHOLE_DATABASE:
        return 1;
    case STRIPPED_DATABASE:
        return 1;
    case 0:
        return -1;
    default:
        return -1;
    }
}

int isInsideArea(int fe, int, int type)
{
    if (!s_isDbmValid)
        return -1;
    if (fe == NO_FE)
        return -1;
    if (fe == CLOSED_FE)
        return 0;
    if (fe < 0) {
        dbmTrace(&traceNavError, s_illegalFe, -1, 390, fe);
        return -1;
    }
    return isInsideType(type);
}

static inline int partOf(int type)
{
    int part;
    switch (type) {
    case WHOLE_DATABASE:
        return 0;
    case STRIPPED_DATABASE:
        if (requestedPart(&part, -1) == 0)
            return part;
        return -1;
    case 0:
        return -1;
    default:
        return -1;
    }
}

void signalLoadedArea()
{
    if (!s_isDbmValid)
        return;
    int type = strippedParts() > 0 ? STRIPPED_DATABASE : WHOLE_DATABASE;
    putArea(NO_FE, partOf(type), type);
}
