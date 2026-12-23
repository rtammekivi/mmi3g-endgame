/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc */
#include "mmiMost.h"

int navSharedMemory(int id, char **base, unsigned *size) __asm__("FUN_08e82a30");

void *memset(void *target, int value, unsigned size);

extern const char s_file[] __asm__("s_09918940");
extern const char s_noData[] __asm__("s_099189b4");
extern const char s_tooSmall[] __asm__("s_099189d0");
extern const char s_cleaned[] __asm__("s_099189ec");

void mostResetMemory(SMostMemory *memory)
{
    if (!memory) {
        navTrace(&mostError, s_file, 55, 0);
        return;
    }
    memset(memory, 0, sizeof(*memory));
    memory->m_version = 3;
    for (int i = 0; i < 8; i++) {
        mostResetTrip(&memory->m_trips[i], 1);
        memory->m_tripStates[i] = 0;
    }
    memory->m_434628 = 0;
    memory->m_state = 0;
    memory->m_434636 = 0;
    memory->m_434640 = 0;
    memory->m_434656 = 50;
    memory->m_434648 = 1;
    memory->m_434652 = 20000;
    memory->m_434660 = -1;
    memory->m_434664 = -1;
}

SMostMemory *mostGetMemory(unsigned *size)
{
    SMostMemory *memory;
    unsigned available;
    if (navSharedMemory(4, (char **)(&memory), &available) < 0) {
        navTrace(&mostWarning, s_noData);
        memory = 0;
    } else if (available < sizeof(SMostMemory)) {
        navTrace(&mostWarning, s_tooSmall);
        memory = 0;
    } else if (memory->m_version != 3) {
        navTrace(&mostNotice, s_cleaned, 3, memory->m_version);
        mostResetMemory(memory);
    }
    if (size)
        *size = available;
    return memory;
}
