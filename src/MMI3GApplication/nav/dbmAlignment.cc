/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memmove=0x0804929c atomic_set_value=0x0804b36c */
#include "dbmMemory.h"

#define NAV_ASSERT(condition, line) \
    if (!(condition)) \
        navAssert(0, qPlatformMostdevCollectNavsubsystemText, line)

char *clearPoolBlock(SMemoryBlock *block, int size) __asm__("FUN_08eba620");
char *shrinkBlock(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
void separateHead(SMemoryBlock *block, SMemoryBlock *head, int offset, int size) __asm__("FUN_08eaed40");
int getInstallState(int isForced) __asm__("FUN_08eb2664");
int isRouteLoading() __asm__("FUN_08ea9e50");
int isLongJourney() __asm__("FUN_08ea78f4");
char *allocateSectors(SMemoryBlock *block, int count) __asm__("FUN_08eba75c");
int clearEvent(unsigned int event) __asm__("FUN_08eba810");
void alignForCd(SMemoryBlock *block, int offset) __asm__("FUN_08ebfbb8");
int checkGivingUp(int error) __asm__("FUN_08ebfca0");
extern "C" void *memmove(void *target, const void *source, unsigned int size);
extern "C" unsigned int atomic_set_value(volatile unsigned int *target, unsigned int bits);

extern volatile unsigned int databaseEvents __asm__("d_09d11b3c");
extern int databaseMode __asm__("d_09d2360c");

enum { SECTOR_SHIFT = 11, CD_ALIGNMENT = 512 };

extern const char qPlatformMostdevCollectNavsubsystemText[] __asm__("s_09895dc4");
extern const char memblkAllocateMemoryCdAlignedText[] __asm__("s_098916bc");
extern const char cdAlignMemPtrIsText[] __asm__("s_09895d48");
extern const char idleText[] __asm__("s_09895e14");
extern const char wgl1Text[] __asm__("s_09895e1c");
extern const char aDSVERYLONGJOURNEYText[] __asm__("s_09895e24");
extern const char dbmCheckForGivingUpText[] __asm__("s_09895e3c");

inline int getMisalignment(const char *memory)
{
    return (((int)memory + CD_ALIGNMENT - 1) & -CD_ALIGNMENT) - (int)memory;
}

char *allocateSectors(SMemoryBlock *block, int count)
{
    int size = count << SECTOR_SHIFT;
    char *memory = clearPoolBlock(block, size + CD_ALIGNMENT - 1);
    if (!memory)
        return 0;
    separateHead(block, 0, 0, getMisalignment(memory));
    shrinkBlock(block, size);
    if (block)
        return block->m_memory;
    navTrace(xacTraceChannel, memblkAllocateMemoryCdAlignedText, -1, 239);
    return 0;
}

int clearEvent(unsigned int event)
{
    return (atomic_set_value(&databaseEvents, event) & event) != 0;
}

void alignForCd(SMemoryBlock *block, int offset)
{
    if (!block) {
        navTrace(xacTraceChannel, cdAlignMemPtrIsText, -1, 235);
        return;
    }
    if (offset) {
        int shift = getMisalignment(block->m_memory + offset);
        if (shift) {
            NAV_ASSERT(offset + shift < block->m_size, 247);
            memmove(block->m_memory + shift, block->m_memory, offset);
            separateHead(block, 0, 0, shift);
        }
    } else {
        separateHead(block, 0, 0, getMisalignment(block->m_memory));
    }
}

int checkGivingUp(int error)
{
    const char *context;
    int result;
    if (databaseMode == 2 && getInstallState(0) == 3) {
        result = (short)error;
        context = idleText;
    } else if (isRouteLoading()) {
        result = (short)error;
        context = wgl1Text;
    } else if (isLongJourney()) {
        result = (short)error;
        context = aDSVERYLONGJOURNEYText;
    } else {
        result = 0;
    }
    if (result)
        navTrace(*(const CNavTraceChannel *)0, dbmCheckForGivingUpText, result, context);
    return result;
}
