/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CRGLaneSignC1Ev=0x082ed6e4 _ZN11CRGLaneSign7CArrowsD1Ev=0x082bf9d0 __movstrSI12_i4=0x0804d180 */
struct SRouteLane {
    unsigned int m_way : 12;
    unsigned int m_12 : 8;
    unsigned int m_mark : 4;
    unsigned int m_divider : 4;
    unsigned int m_28 : 4;
    int m_4;
    char m_directions[4];
};
class CRGLaneSign {
public:
    CRGLaneSign();
    int m_kind;
    int m_flags;
    class CArrows {
    public:
        ~CArrows();
        int m_0[4];
    } m_arrows;
};
class CRGWayInfo {
public:
    virtual ~CRGWayInfo();
    virtual void slot2();
    virtual void slot3();
    virtual short *data();
};
struct CRGLaneSigns {
    int m_0;
    char m_lanes[200];
    int m_way;
    int m_from;
    int m_to;
    char m_wayKind[4];
    char m_signs[800];
    int m_number;
    short m_id;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char crgwgtlaneinfoUnknownLaneDividerMarkingD[] __asm__("s_0947ba9c");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int areSignsFull(const void *signs) __asm__("FUN_082ed2a4");
SRouteLane *laneAt(void *lanes, unsigned int index) __asm__("FUN_08286712");
void addArrow(void *arrows, const unsigned char *arrow) __asm__("FUN_082ed4e4");
int areArrowsFull(void *arrows) __asm__("FUN_082ed508");
int hasDirection(const void *directions, int direction) __asm__("FUN_082e81ec");
void addFlag(void *flags, int flag) __asm__("FUN_082ed524");
void addSign(void *signs, const CRGLaneSign *sign) __asm__("FUN_082ed5a4");
SRouteLane lastLane(void *lanes) __asm__("FUN_082ed628");
int nextNumber() __asm__("FUN_082ed258");
int isWayEmpty(const void *way) __asm__("FUN_08286cf0");
int wayId(const void *way) __asm__("FUN_082866f2");
const int *wayStart(const void *way) __asm__("FUN_082ed156");
const int *wayEnd(const void *way) __asm__("FUN_082ed16a");
const short *wayKind(const void *way) __asm__("FUN_082ed17e");
void clearKind(void *kind) __asm__("FUN_08286840");
void clearSigns(void *signs) __asm__("FUN_082ed27c");
void *lanesOf(void *way) __asm__("FUN_082e72de");
int assignLanes(void *to, const void *from) __asm__("FUN_0829da8c");
int isLaneUsed(const SRouteLane *lane) __asm__("FUN_082870c0");
void removeLanes(void *lanes, int (*isRemoved)(const SRouteLane *lane)) __asm__("FUN_082ed538");
void sortLanes(void *lanes) __asm__("FUN_08286c38");
unsigned int laneCount(void *lanes) __asm__("FUN_08286a0c");

void addDivider(CRGLaneSigns *self, unsigned int index) __asm__("FUN_082ed7b4");
void addLaneSign(CRGLaneSigns *self, unsigned int index) __asm__("FUN_082ed948");
void addLastDivider(CRGLaneSigns *self) __asm__("FUN_082ed710");
void updateLaneSigns(CRGLaneSigns *self, CRGWayInfo *info) __asm__("FUN_082edaa4");

void addDivider(CRGLaneSigns *self, unsigned int index)
{
    if (!areSignsFull(self->m_signs)) {
        CRGLaneSign sign;
        if (index == 0) {
            sign.m_kind = 128;
        } else {
            switch (laneAt(self->m_lanes, index)->m_divider) {
            case 0:
                sign.m_kind = 0;
                break;
            case 1:
                sign.m_kind = 129;
                break;
            case 2:
                sign.m_kind = 128;
                break;
            case 3:
                sign.m_kind = 128;
                break;
            case 4:
                sign.m_kind = 131;
                break;
            case 5:
                sign.m_kind = 130;
                break;
            case 6:
                sign.m_kind = 129;
                break;
            case 7:
                sign.m_kind = 128;
                break;
            case 8:
                sign.m_kind = 129;
                break;
            case 9:
                sign.m_kind = 129;
                break;
            case 10:
                sign.m_kind = 129;
                break;
            case 11:
                sign.m_kind = 0;
                break;
            case 15:
                sign.m_kind = 129;
                break;
            default:
                rgTrace(s_infoTrace, crgwgtlaneinfoUnknownLaneDividerMarkingD, laneAt(self->m_lanes, index)->m_divider);
                break;
            }
        }
        unsigned char arrow = 0;
        addArrow(&sign.m_arrows, &arrow);
        if (hasDirection(laneAt(self->m_lanes, index)->m_directions, 1))
            addFlag(&sign.m_flags, 8);
        if (index != 0 && hasDirection(laneAt(self->m_lanes, index - 1)->m_directions, 1))
            addFlag(&sign.m_flags, 8);
        addSign(self->m_signs, &sign);
    }
}
void addLaneSign(CRGLaneSigns *self, unsigned int index)
{
    if (!areSignsFull(self->m_signs)) {
        CRGLaneSign sign;
        SRouteLane *lane = laneAt(self->m_lanes, index);
        if (lane->m_way <= 1) {
            unsigned char arrow = 0;
            addArrow(&sign.m_arrows, &arrow);
        } else {
            unsigned char arrow = 0;
            addArrow(&sign.m_arrows, &arrow);
            unsigned char direction = 32;
            for (unsigned int mask = 128; mask > 1 && !areArrowsFull(&sign.m_arrows); mask >>= 1, direction += 32) {
                if (lane->m_way & mask) {
                    unsigned int value = direction | 1;
                    unsigned char marked = value;
                    addArrow(&sign.m_arrows, &marked);
                }
            }
        }
        if (lane->m_mark == 1)
            sign.m_kind = hasDirection(lane->m_directions, 2) ? 15 : 16;
        else
            sign.m_kind = 13;
        if (hasDirection(lane->m_directions, 1))
            addFlag(&sign.m_flags, 8);
        if (lane->m_4 == 2)
            addFlag(&sign.m_flags, 2);
        else if (lane->m_4 == 3)
            addFlag(&sign.m_flags, 1);
        addSign(self->m_signs, &sign);
    }
}
static inline void addPlainArrow(void *arrows)
{
    unsigned char arrow = 0;
    addArrow(arrows, &arrow);
}
void addLastDivider(CRGLaneSigns *self)
{
    if (!areSignsFull(self->m_signs)) {
        CRGLaneSign sign;
        sign.m_kind = 128;
        SRouteLane lane = (addPlainArrow(&sign.m_arrows), lastLane(self->m_lanes));
        if (hasDirection(lane.m_directions, 1))
            addFlag(&sign.m_flags, 8);
        addSign(self->m_signs, &sign);
    }
}
void updateLaneSigns(CRGLaneSigns *self, CRGWayInfo *info)
{
    if (!info->data())
        return;
    short *data = info->data();
    char *way = (char *)data + 1532;
    if (!isWayEmpty(way)) {
        self->m_id = *data;
        self->m_number = nextNumber();
        self->m_way = wayId(way);
        self->m_from = *wayStart(way);
        self->m_to = *wayEnd(way);
        *(short *)self->m_wayKind = *wayKind(way);
    } else {
        self->m_id = 0;
        self->m_number = 0;
        self->m_way = 0;
        self->m_from = 0;
        self->m_to = 0;
        clearKind(self->m_wayKind);
    }
    clearSigns(self->m_signs);
    if (self->m_number) {
        assignLanes(self->m_lanes, lanesOf((char *)data + 1532));
        removeLanes(self->m_lanes, isLaneUsed);
        sortLanes(self->m_lanes);
        for (unsigned int i = 0; i < laneCount(self->m_lanes) && !areSignsFull(self->m_signs); i++) {
            addDivider(self, i);
            addLaneSign(self, i);
        }
        addLastDivider(self);
    }
}
