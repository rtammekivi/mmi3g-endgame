/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CScoutWayFlags {
    int m_values[7];
    unsigned int m_type : 3;
    unsigned int m_unused : 18;
    unsigned int m_isForward : 1;
    unsigned int m_isBackward : 1;
    unsigned int m_unused2 : 9;
    unsigned int m_unused3 : 7;
    unsigned int m_isRamp : 1;
    unsigned int m_unused4 : 24;
    int m_values2[7];
    short m_value;
    char m_isReverse;
};

int readScoutWay(int way, int segment, CScoutWayFlags *info) __asm__("FUN_082731a4");
int readWayFlags(int way, short *isForward, short *isBackward, short *isRamp, short *type) __asm__("FUN_08239270");

int readWayFlags(int way, short *isForward, short *isBackward, short *isRamp, short *type)
{
    CScoutWayFlags info;
    if (readScoutWay(way & 0xffff7ffe, way & 1, &info))
        return 0;
    *type = info.m_type;
    *isRamp = info.m_isRamp;
    if (info.m_isReverse) {
        *isForward = info.m_isBackward;
        *isBackward = info.m_isForward;
    } else {
        *isBackward = info.m_isBackward;
        *isForward = info.m_isForward;
    }
    return way;
}
