/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc _ZN11SSectorNodeC1ERKS_=0x082a6e60 _ZN8SArmListD1Ev=0x0821e9f4 */
extern "C" void *memset(void *to, int value, unsigned int size);
struct SSectorArm {
    short m_heading;
    char m_isLeft;
    signed char m_sector;
    int m_way;
};
struct SArmList {
    ~SArmList();
    int m_0[82];
};
struct SSectorNode {
    SSectorNode(const SSectorNode &other);
    short m_heading;
    char m_2;
    signed char m_sector;
    char m_4[12];
    SArmList m_arms;
};

int compareArms(const void *left, const void *right) __asm__("FUN_0828b1d4");
void sortArms(SArmList *arms, int (*compare)(const void *left, const void *right)) __asm__("FUN_082c0f44");
short slotOf(int kind, signed char sector) __asm__("FUN_082c0804");
short slotHeading(short slot) __asm__("FUN_082c0896");
const SSectorArm *armAt(const SArmList *arms, unsigned int index) __asm__("FUN_0828ccec");
int armCount(const SArmList *arms) __asm__("FUN_0828f8c0");

int collectSlots(int kind, const SSectorNode *source, short *headings, int *ways, int unused, int isAll) __asm__("FUN_082c0f90");

int collectSlots(int kind, const SSectorNode *source, short *headings, int *ways, int unused, int isAll)
{
    int count = 0;
    signed char slots[16];
    memset(slots, -1, 16);
    SSectorNode node(*source);
    sortArms(&node.m_arms, compareArms);
    short slot = slotOf(kind, node.m_sector);
    slots[slot] = 127;
    short own = slot;
    *headings++ = slotHeading(slot);
    *ways++ = count;
    count = 1;
    for (int i = 0; i < armCount(&node.m_arms); i++) {
        short slot = slotOf(kind, armAt(&node.m_arms, i)->m_sector);
        if (slots[slot] == 127) {
            if (armAt(&node.m_arms, i)->m_sector < node.m_sector)
                slot--;
            else
                slot++;
        } else if (slots[slot] >= 0) {
            if (i > 1 && slots[slot - 1] < 0) {
                slots[slot - 1] = slots[slot];
            } else {
                slot++;
                if (slot > 15)
                    slot = 0;
            }
        }
        if (slots[slot] < 0)
            slots[slot] = i;
    }
    for (int i = 0; i <= 15; i++) {
        int isSided = (isAll ^ 1) & 1;
        if (!isSided || i < own) {
            int index = slots[i];
            if (((index >= 0) & (index != 127)) != 0) {
                *headings++ = slotHeading(i);
                *ways++ = armAt(&node.m_arms, index)->m_way;
                count = (short)(count + 1);
            }
        }
    }
    return count;
}
