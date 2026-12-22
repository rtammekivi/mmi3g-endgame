/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 _ZN4SArmC1Ev=0x08286f9c */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct SArm {
    SArm();
    int m_0;
    int m_4;
    unsigned char m_8;
};

struct SArmPoint {
    int m_0[4];
};

struct SArmList {
    char m_0[4];
    SArm m_arms[16];
    unsigned int m_count;
};

struct SArmPointList {
    char m_0[4];
    SArmPoint m_points[20];
    unsigned int m_count;
};

struct SLaneArm {
    unsigned int m_kind : 12;
    char m_4[8];
    int m_c;
    int m_10;
    short m_14;
    char m_16[2];
    int m_isEmpty;
};


extern int s_updateNumber __asm__("d_09a32f80");

unsigned int armCount(const SArmList *list) __asm__("FUN_08286a0c");
unsigned int storedArmCount(const SArmList *list) __asm__("FUN_082869f6");
unsigned int pointCount(const SArmPointList *list) __asm__("FUN_0828f8c0");
void initLaneArm(SLaneArm *arm) __asm__("FUN_08286f6c");
int hasArm(const SLaneArm *arm) __asm__("FUN_082870c0");

void createLaneArm(SLaneArm *const arm) __asm__("FUN_082e723c");
void removePoints(SArmPointList *list, int (*isRemoved)(const SArmPoint *point)) __asm__("FUN_082ec6a8");
int nextUpdateNumber() __asm__("FUN_082ed258");
void removeArms(SArmList *list, int (*isRemoved)(const SArm *arm)) __asm__("FUN_082ed538");
SArm armAt(const SArmList *list, unsigned int index) __asm__("FUN_082ed5e0");
SArm lastArm(const SArmList *list) __asm__("FUN_082ed628");

void createLaneArm(SLaneArm *const arm)
{
    initLaneArm(arm);
    arm->m_c = 0;
    arm->m_14 = 7;
    arm->m_10 = 0;
    arm->m_isEmpty = 0;
    arm->m_kind = 1;
    arm->m_isEmpty = hasArm(arm) ^ 1;
}

void removePoints(SArmPointList *list, int (*isRemoved)(const SArmPoint *point))
{
    if (isRemoved) {
        SArmPoint *from = list->m_points;
        unsigned int count = 0;
        unsigned int i = 0;
        SArmPoint *to = from;
        for (; i < pointCount(list); i++, from++) {
            if (!isRemoved(from)) {
                count++;
                memcpy(to++, from, 16);
            }
        }
        list->m_count = count;
    }
}

int nextUpdateNumber()
{
    s_updateNumber++;
    if (s_updateNumber == 0)
        s_updateNumber = 1;
    return s_updateNumber;
}

void removeArms(SArmList *list, int (*isRemoved)(const SArm *arm))
{
    if (isRemoved) {
        SArm *from = list->m_arms;
        unsigned int count = 0;
        unsigned int i = 0;
        SArm *to = from;
        for (; i < armCount(list); i++, from++) {
            if (!isRemoved(from)) {
                count++;
                *to++ = *from;
            }
        }
        list->m_count = count;
    }
}

SArm armAt(const SArmList *list, unsigned int index)
{
    if (index < list->m_count)
        return list->m_arms[index];
    return SArm();
}

SArm lastArm(const SArmList *list)
{
    if (storedArmCount(list))
        return armAt(list, storedArmCount(list) - 1);
    return SArm();
}
