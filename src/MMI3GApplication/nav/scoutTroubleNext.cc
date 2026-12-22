/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CTroubleLink {
    int m_way;
    int m_values[3];
    unsigned int m_type : 3;
    unsigned int m_unused : 7;
    unsigned int m_level : 3;
    unsigned int m_unused2 : 8;
    unsigned int m_isOpenBackward : 1;
    unsigned int m_isOpenForward : 1;
    unsigned int m_unused3 : 9;
    unsigned int m_unused4 : 7;
    unsigned int m_isRamp : 1;
    unsigned int m_unused5 : 24;
    int m_values2[7];
    short m_value;
    char m_isReverse;
};

struct CTroubleWay {
    int m_values[7];
    unsigned int m_type : 3;
    unsigned int m_unused : 7;
    unsigned int m_level : 3;
    unsigned int m_unused2 : 19;
    int m_values3[9];
    short m_linkCount;
    CTroubleLink m_links[12];
};

extern unsigned short scoutReadCount __asm__("d_09c43e3a");

int readTroubleWay(int way, int isReverse, CTroubleWay *info) __asm__("FUN_082700f0");
int getNextTroubleWay(int way, short *isOpen, short *isOpenBackward, short *isRamp, short *minimum)
    __asm__("FUN_08239304");

int getNextTroubleWay(int way, short *isOpen, short *isOpenBackward, short *isRamp, short *minimum)
{
    CTroubleWay info;
    short best = 100;
    int found = -1;
    scoutReadCount++;
    if (readTroubleWay(way & 0xffff7ffe, way & 1, &info))
        return 0;
    for (int i = 0; i < info.m_linkCount; i++) {
        if (info.m_links[i].m_way != (way & 0xffff7ffe) && (int)info.m_links[i].m_type < best) {
            best = info.m_links[i].m_type;
            found = i;
        }
    }
    if (found == -1 || info.m_links[found].m_type != info.m_type || info.m_links[found].m_level != info.m_level)
        return 0;
    best = 100;
    for (int i = 0; i < info.m_linkCount; i++) {
        if (i != found && info.m_links[i].m_way != (way & 0xffff7ffe) && (int)info.m_links[i].m_type < best)
            best = info.m_links[i].m_type;
    }
    *minimum = best;
    *isRamp = info.m_links[found].m_isRamp;
    if (info.m_links[found].m_isReverse) {
        *isOpen = info.m_links[found].m_isOpenForward;
        *isOpenBackward = info.m_links[found].m_isOpenBackward;
    } else {
        *isOpenBackward = info.m_links[found].m_isOpenForward;
        *isOpen = info.m_links[found].m_isOpenBackward;
    }
    int isReverse = info.m_links[found].m_isReverse == 1;
    return info.m_links[found].m_way | isReverse;
}

