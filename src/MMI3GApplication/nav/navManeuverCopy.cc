/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct SManeuverSource {
    char m_0[4];
    int m_4;
    short m_isRecalculating;
    short m_isCalculating;
    char m_c[12];
    short m_number;
    char m_1a[2];
    int m_type;
    int m_state;
    char m_24[4];
    int m_kind;
    short m_lanes;
    char m_2e[14];
    int m_time;
    char m_40[6];
    short m_angle;
    char m_turn[14];
    char m_56[54];
    int m_length;
};

struct SManeuverElement {
    short m_number;
    char m_2[2];
    int m_type;
    short m_lanes;
    char m_a[2];
    int m_kind;
    char m_10[4];
    int m_length;
    int m_time;
    char m_1c[344];
    char m_map[1160];
    char m_5fc[244];
};

struct SManeuverData {
    char m_0[4];
    SManeuverElement m_element;
    int m_4;
    short m_angle;
    char m_6fa[2];
    char m_turn[14];
    char m_70a[2];
    int m_state;
    int m_isCalculating;
    int m_isRecalculating;
};

struct SManeuverCopy {
    const SManeuverSource *m_source;
    const void *m_map;
    SManeuverData m_data;
};

struct CRGManElement {
    short m_id;
    char m_2[1530];
    char m_way[4];
};

class CRGManeuverInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const CRGManElement *getElement();
    virtual const void *getTurn();
    virtual void v6();
    virtual int getKind();
    virtual short getDestinationAngle();
    virtual int getGuidanceState();
    virtual int isCalculating();
    virtual int isRecalculating();
};

struct SManeuverCache {
    char m_0[4];
    char m_element[4];
    char m_8[1772];
    int m_kind;
    short m_angle;
    char m_6fa[2];
    char m_turn[14];
    char m_70a[2];
    int m_state;
    int m_isCalculating;
    int m_isRecalculating;
};


int copyElement(void *to, const CRGManElement *from) __asm__("FUN_082a4358");
int wayId(const void *way) __asm__("FUN_082866f2");
int wayDirection(const void *way) __asm__("FUN_082c4804");

void cacheManeuver(SManeuverCache *self, CRGManeuverInfo *info) __asm__("FUN_082e9c54");
int isOtherManeuver(void *self, CRGManeuverInfo *first, CRGManeuverInfo *second) __asm__("FUN_082ed1a8");

void cacheManeuver(SManeuverCache *self, CRGManeuverInfo *info)
{
    if (info->getElement())
        copyElement(self->m_element, info->getElement());
    if (info->getTurn())
        memcpy(self->m_turn, info->getTurn(), 14);
    self->m_kind = info->getKind();
    self->m_angle = info->getDestinationAngle();
    self->m_state = info->getGuidanceState();
    self->m_isCalculating = info->isCalculating();
    self->m_isRecalculating = info->isRecalculating();
}

int isOtherManeuver(void *self, CRGManeuverInfo *first, CRGManeuverInfo *second)
{
    if (!first->getElement() || !second->getElement())
        return 0;
    const CRGManElement *left = first->getElement();
    const CRGManElement *right = second->getElement();
    int isOther = 0;
    if (wayId(left->m_way) != wayId(right->m_way) || wayDirection(left->m_way) != wayDirection(right->m_way) || left->m_id != right->m_id)
        isOther = 1;
    return isOther;
}
