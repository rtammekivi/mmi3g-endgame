/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CTroubleLink {
    int m_way;
    int m_values[3];
    unsigned int m_class : 3;
    unsigned int m_unused : 5;
    unsigned int m_kind : 2;
    unsigned int m_unused2 : 22;
    int m_values2[9];
};

struct CTroubleWay {
    int m_values[7];
    unsigned int m_class : 3;
    unsigned int m_unused : 29;
    int m_values2[9];
    short m_linkCount;
    CTroubleLink m_links[12];
};

int readTroubleWay(int way, int isReverse, CTroubleWay *info) __asm__("FUN_082700f0");
int findOnlyLink(int way, int isReverse) __asm__("FUN_0823c844");

int findOnlyLink(int way, int isReverse)
{
    int link = 0;
    int hasOther = 0;
    CTroubleWay info;
    if (readTroubleWay(way, isReverse, &info) == -1)
        return 0;
    for (short i = 0; info.m_linkCount > i; i++) {
        unsigned int roadClass = info.m_class;
        const CTroubleLink &next = info.m_links[i];
        if (next.m_way == way)
            continue;
        if (!next.m_kind) {
            if (next.m_class == (unsigned short)roadClass) {
                if (!link)
                    link = next.m_way;
                else
                    return 0;
            } else if (next.m_class < (unsigned short)roadClass) {
                return 0;
            }
        } else {
            hasOther = 1;
        }
    }
    if (!hasOther)
        return 0;
    return link;
}
