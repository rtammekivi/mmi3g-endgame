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

struct CWayClassInfo {
    unsigned int m_class;
    int m_values[19];
};

int readWayClass(int way, CWayClassInfo *info) __asm__("FUN_08ecb728");

class CWayClassReader {
public:
    int getWayClass(int way) __asm__("FUN_08220d14");
};

int CWayClassReader::getWayClass(int way)
{
    int wayClass = 0;
    CWayClassInfo info;
    if (!readWayClass(way, &info)) {
        switch (info.m_class) {
        case 6:
            wayClass = 3;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 10:
        case 11:
        case 12:
        case 13:
            wayClass = 1;
            break;
        case 7:
        case 8:
        case 9:
            wayClass = 2;
            break;
        case 14:
            wayClass = 4;
            break;
        }
    }
    return wayClass;
}
