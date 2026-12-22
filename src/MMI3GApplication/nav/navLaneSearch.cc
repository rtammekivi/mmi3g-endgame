/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8SWayListC1Ev=0x082951a4 _ZN8SWayListD1Ev=0x0829475c _ZN8SWayInfoC1Ev=0x08286ec0 _ZN8SWayInfoD1Ev=0x08286828 */
struct SWayList {
    SWayList();
    ~SWayList();
    int m_0[170];
};

struct SWayInfo {
    SWayInfo();
    ~SWayInfo();
    int m_0[60];
};

struct SLaneManeuver {
    char m_0[662];
    signed char m_isLinked;
    char m_297[2665];
    int m_endIndex;
    int m_way;
};


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneDbErr1[] __asm__("s_0947b3dc");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isManeuverActive(SLaneManeuver *maneuver) __asm__("FUN_0821e930");
int readWay(SWayInfo *way, int id) __asm__("FUN_08286900");
int isWayEmpty(const SWayInfo *way) __asm__("FUN_08286cf0");

int lastLaneIndex(void *self, SLaneManeuver *maneuver, SLaneManeuver *next) __asm__("FUN_082e843c");

int lastLaneIndex(void *self, SLaneManeuver *maneuver, SLaneManeuver *next)
{
    int index = -1;
    if (maneuver) {
        index = maneuver->m_endIndex;
        if (next && next->m_isLinked > 0 && isManeuverActive(next)) {
            SWayInfo way;
            if (readWay(&way, next->m_way)) {
                if (!isWayEmpty(&way))
                    index = index >= next->m_endIndex ? -1 : next->m_endIndex;
            } else
                rgTrace(s_infoTrace, zflaneDbErr1);
        }
    }
    return index;
}
