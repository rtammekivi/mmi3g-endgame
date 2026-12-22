/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_expandWay[] __asm__("s_094265c8");
extern const char s_expandError[] __asm__("s_094265e8");

void traceMessage(const char *format, ...) __asm__("FUN_08e830f0");

struct CTroubleLink {
    int m_way;
    int m_values[3];
    int m_flags;
    int m_values2[8];
    short m_value;
    char m_isReverse;

    int getId() const { return (m_isReverse == 1) | m_way; }
};

struct CTroubleWay {
    int m_values[3];
    int m_way;
    int m_values2[3];
    int m_flags;
    int m_values3[9];
    short m_linkCount;
    CTroubleLink m_links[12];
};

int readTroubleWay(int way, int isReverse, CTroubleWay *info) __asm__("FUN_082700f0");
void addTroubleWay(int way) __asm__("FUN_08239200");
void expandTroubleWay(int from, int way) __asm__("FUN_0823850c");

void expandTroubleWay(int from, int way)
{
    traceMessage(s_expandWay, from, way);
    CTroubleWay info;
    int next;
    if (readTroubleWay(way & 0xffff7ffe, (way & 1) ^ 1, &info)) {
        next = way;
    } else {
        int type = info.m_flags & 7;
        int count = 0;
        for (;;) {
            int found = -1;
            for (int i = 0; i < info.m_linkCount; i++) {
                if (info.m_links[i].m_way != info.m_way && (info.m_links[i].m_flags & 7) == type) {
                    if (found != -1)
                        goto failed;
                    found = i;
                }
            }
            if (found == -1)
                goto failed;
            way = info.m_links[found].getId();
            if (readTroubleWay(info.m_links[found].m_way, info.m_links[found].m_isReverse, &info) == -1) {
                next = way & 0xffff7ffe;
                if (~way & 1)
                    next |= 1;
                break;
            }
            if (++count > 9999)
                goto failed;
        }
    }
    if (next) {
        addTroubleWay(next);
    } else {
    failed:
        SCOUT_ERROR(s_expandError, 50, 1047);
    }
}
