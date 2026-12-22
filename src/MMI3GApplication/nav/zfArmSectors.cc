/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSectorArm {
    short m_heading;
    char m_isLeft;
    signed char m_sector;
    int m_way;
};
struct SSectorNode {
    short m_heading;
    char m_2;
    signed char m_sector;
    char m_4[12];
    char m_arms[4];
};

short normalizeHeading(int heading) __asm__("FUN_082c0794");
int headingSector(int heading) __asm__("FUN_082c07d0");
const SSectorArm *armAt(const void *arms, unsigned int index) __asm__("FUN_0828c7e2");
int armCount(const void *arms) __asm__("FUN_0828f8c0");

void collectSectors(int isLeft, SSectorNode *node, int *mask, short *own, short *other, int isAll) __asm__("FUN_082c0d30");

void collectSectors(int isLeft, SSectorNode *node, int *mask, short *own, short *other, int isAll)
{
    *mask = 0;
    int heading = node->m_heading;
    if (heading > 180)
        heading = 180;
    if (heading < -180)
        heading = -180;
    heading = normalizeHeading(heading);
    *own = headingSector(heading);
    *other = 8;
    for (int i = 0; i < armCount(node->m_arms); i++) {
        if (armAt(node->m_arms, i)->m_heading > 180 || armAt(node->m_arms, i)->m_heading < -180)
            continue;
        int sector = headingSector(normalizeHeading(armAt(node->m_arms, i)->m_heading));
        if (sector == 8 || *own == sector)
            continue;
        int isSided = (isAll ^ 1) & 1;
        if (isSided) {
            if (!armAt(node->m_arms, i)->m_isLeft && isLeft)
                continue;
            if (armAt(node->m_arms, i)->m_isLeft && !isLeft)
                continue;
            if (isLeft) {
                if (*own > 8) {
                    if (sector <= 8 || *own <= sector)
                        continue;
                } else if (sector <= 8 && *own <= sector) {
                    continue;
                }
            } else {
                if (*own > 8) {
                    if (sector > 7 && *own >= sector)
                        continue;
                } else if (sector > 7 || *own >= sector) {
                    continue;
                }
            }
        }
        *mask |= 1 << sector;
    }
}
