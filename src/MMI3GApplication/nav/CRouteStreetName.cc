/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

enum { NO_WAY = 0x3ffff };

extern const CNavTraceChannel segmentTrace __asm__("d_09b9e824");
extern const char s_secondToFailed[] __asm__("s_09422d80");
extern const char s_firstFromFailed[] __asm__("s_09422dcc");
extern const char s_fromFailed[] __asm__("s_09422e14");
extern const char s_toFailed[] __asm__("s_09422e60");
extern const char s_noName[] __asm__("s_09422eac");
extern const char *nameSeparator __asm__("d_09a32a48");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CManeuverRoad {
public:
    int getFrom() __asm__("FUN_082273dc");
    int getTo() __asm__("FUN_082273ec");
    int isValid() __asm__("FUN_082274a0");
    int getSuffix() __asm__("FUN_08227480");
};

int readWayName(int way, char *name, int size) __asm__("FUN_08279acc");
void appendSuffix(int suffix, char *name) __asm__("FUN_08edcbe0");
void appendText(char *text, const char *part, int size) __asm__("FUN_08edb6e4");
int getStreetName(CManeuverRoad *road, char *name, int isCrossing) __asm__("FUN_08223e38");

int getStreetName(CManeuverRoad *road, char *name, int isCrossing)
{
    int isRead = 0;
    if (name) {
        name[0] = 0;
        int from = road->getFrom();
        int to = road->getTo();
        if (road->isValid()) {
            if (areBoth(from != NO_WAY, to != NO_WAY) && isCrossing) {
                char first[224];
                char second[224];
                if (!readWayName(from, first, sizeof(first))) {
                    isRead = 1;
                    appendSuffix(road->getSuffix(), first);
                    appendText(name, first, sizeof(first));
                    if (!readWayName(to, second, sizeof(second))) {
                        appendText(name, nameSeparator, sizeof(second));
                        appendText(name, second, sizeof(second));
                    } else {
                        navTrace(segmentTrace, s_secondToFailed, to);
                    }
                } else {
                    navTrace(segmentTrace, s_firstFromFailed, from);
                }
            } else if (from != NO_WAY) {
                if (!readWayName(from, name, 224)) {
                    isRead = 1;
                    appendSuffix(road->getSuffix(), name);
                } else {
                    navTrace(segmentTrace, s_fromFailed, from);
                }
            } else if (to != NO_WAY) {
                if (!readWayName(to, name, 224))
                    isRead = 1;
                else
                    navTrace(segmentTrace, s_toFailed, to);
            } else {
                navTrace(segmentTrace, s_noName);
            }
        }
    }
    return isRead;
}
