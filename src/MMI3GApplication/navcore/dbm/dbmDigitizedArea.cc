/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmTrace.h"

enum { NO_FE = -1, CLOSED_FE = -2, WHOLE_DATABASE = 1, STRIPPED_DATABASE = 3 };

extern short s_areaFe __asm__("d_09a5bec8");
extern int s_areaPart __asm__("d_09a5bec4");
extern int s_areaType __asm__("d_09a5bec0");
extern const char s_illegalFe[] __asm__("s_09897660");

extern int s_isAreaInitialized __asm__("d_09a5becc");
extern const char s_putFe[] __asm__("s_098976f0");
extern const char s_putArea[] __asm__("s_09897738");
extern const char s_areaChanged[] __asm__("s_0989777c");

const char *feName(int fe) __asm__("FUN_08eb5ba4");
void signalAreaChanged(int isInside, int isWhole) __asm__("FUN_08ea2c04");
int isMapDisc() __asm__("FUN_08f4a8fc");
int isWholeArea(int fe, int part, int type) __asm__("FUN_08ec1e0c");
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

void putArea(int fe, int part, int type)
{
    short oldFe;
    int oldPart;
    int oldType;
    enterNav();
    int wasInitialized = s_isAreaInitialized;
    if (!wasInitialized)
        s_isAreaInitialized = 1;
    leaveNav();
    if (areBoth(s_isDbmValid != 0, fe >= 0) && s_dbmHeader->m_feCount > fe)
        dbmTrace(&traceDbm, s_putFe, feName(fe), fe, part, type);
    else
        dbmTrace(&traceDbm, s_putArea, fe, part, type);
    int isInside = isInsideArea(fe, part, type);
    int isWhole = isWholeArea(fe, part, type);
    readArea(&oldFe, &oldPart, &oldType);
    enterNav();
    s_areaFe = fe;
    s_areaPart = part;
    s_areaType = type;
    leaveNav();
    if (isInside != isInsideArea(oldFe, oldPart, oldType) || isWhole != isWholeArea(oldFe, oldPart, oldType) || !wasInitialized) {
        dbmTrace(&traceDbm, s_areaChanged, isInside, isWhole);
        signalAreaChanged(isInside, isWhole);
    }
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

static inline int fullState()
{
    int state = isMapDisc();
    if (state > 0)
        return 0;
    return state == 0 ? 1 : -1;
}

static inline int fullType(int type)
{
    switch (type) {
    case WHOLE_DATABASE:
        return 1;
    case STRIPPED_DATABASE:
        return fullState();
    case 0:
        return -1;
    default:
        return -1;
    }
}

static inline int wholeAreaForFe(int fe, int type)
{
    if (fe == NO_FE)
        return -1;
    if (fe == CLOSED_FE)
        return 0;
    if (fe < 0) {
        dbmTrace(&traceNavError, s_illegalFe, -1, 476, fe);
        return -1;
    }
    return fullType(type);
}

int isWholeArea(int fe, int, int type)
{
    if (!s_isDbmValid)
        return -1;
    return wholeAreaForFe(fe, type);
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
