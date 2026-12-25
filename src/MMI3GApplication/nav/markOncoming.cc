/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "zfCounterWays.h"

struct SCrossState {
    char m_0[16];
    unsigned int m_flags0 : 5;
    unsigned int m_hasOncoming : 1;
    unsigned int m_flags6 : 26;
};

void copyPosition(int *to, const int *from) __asm__("FUN_082c2ecc");
int isPositionEmpty(const int *position) __asm__("FUN_082cc47e");
int positionKind(const int *position) __asm__("FUN_082cc494");
int positionSide(const int *position) __asm__("FUN_082cc4ac");
int wayIdOf(const int *position) __asm__("FUN_082cc458");
unsigned int wayClassOf(const int *position) __asm__("FUN_082cc46a");

void markOncoming(SCrossState *self, const SCrossTree &tree, int way) __asm__("FUN_082cc558");

void markOncoming(SCrossState *self, const SCrossTree &tree, int way)
{
    int position;
    copyPosition(&position, &tree.m_position);
    self->m_hasOncoming = 0;
    if (isPositionEmpty(&position) || positionKind(&position) || positionSide(&position)) {
        self->m_hasOncoming = 1;
        return;
    }
    const SCrossWay *other = tree.m_ways;
    int sides = 0;
    for (short i = tree.m_count - 1; ((sides != 3) & (i >= 0)) != 0; i--, other++) {
        int next;
        copyPosition(&next, &other->m_id);
        if (wayIdOf(&next) == wayIdOf(&position))
            continue;
        if (wayIdOf(&next) == (way & ~0x8001))
            continue;
        if (wayClassOf(&next) == wayClassOf(&position) || wayClassOf(&next) <= 3)
            sides |= ~(other->m_flags >> 3) & 3;
    }
    self->m_hasOncoming = sides & 1;
}
