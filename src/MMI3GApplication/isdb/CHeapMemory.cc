/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strcpy=0x08048cd0 _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV11CHeapMemory=0x099f5570 _ZN11CHeapMemoryC2Eh=0x092534cc _ZN11CHeapMemoryC1Eh=0x092534f0 _ZN11CHeapMemoryD2Ev=0x09253514 _ZN11CHeapMemoryD1Ev=0x09253530 _ZN11CHeapMemoryD0Ev=0x0925354c */
#include "CGnTrace.h"
#include "CHeapMemory.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceCreate __asm__("d_099f570c");
extern const char s_heapMemory[] __asm__("s_099f5700");
extern const char s_isCreated[] __asm__("s_099f5690");
extern const char s_canNotInstantiate[] __asm__("s_099f56a4");

CHeapMemory::CHeapMemory(unsigned char type) : CHeapObject(type, 0)
{
    CGnTraceNull trace;
}

CHeapMemory::~CHeapMemory()
{
    CGnTraceNull trace;
}

int CHeapMemory::create(unsigned size, CHeapManagement &heap, CHeapObjectPointer &heapMemory)
{
    CGnTraceScope trace(&traceCreate);
    CHeapMemory *memory = new (&heap, size) CHeapMemory(3);
    if (!memory) {
        GN_ASSERT(&traceCreate, GnError, 59, s_isCreated, (s_canNotInstantiate));
        return 0;
    }
    heapMemory.set(memory);
    return 1;
}

void CHeapMemory::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        strcpy(description, s_heapMemory);
}
