/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN26CHeapLoadableMemoryPointerD1Ev=0x08cc48ec _ZN29SOrionContainerObjectCreationC1ER14COrionDatabaseR26CHeapLoadableMemoryPointer=0x08ce40fc memset=0x0804b7cc */
#include "COrionContainerObject.h"

enum { HeapType_Allocated = 3, PointerAmount = 5 };

extern const CGnTraceContext traceCheck __asm__("d_0982a8f4");
extern const UInt32 pointerOffsets[PointerAmount] __asm__("d_0982a900");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_typeBroken[] __asm__("s_09829b8c");
extern const char s_sizeBroken[] __asm__("s_09829bbc");
extern const char s_memoryLine[] __asm__("s_09829bf0");

SOrionContainerObjectCreation::SOrionContainerObjectCreation(COrionDatabase &database,
                                                             CHeapLoadableMemoryPointer &memory)
    : SOrionContainerCreationState(database, memory), m_memberAmount(0), m_partAmount(0), m_arrayAmount(0),
      m_decompressionAmount(0)
{
}

void checkCreation(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceCheck);
    for (UInt8 i = 0; i < PointerAmount; i++) {
        CHeapObject *object =
            *reinterpret_cast<CHeapObject **>(reinterpret_cast<char *>(&creation) + pointerOffsets[i]);
        if (!object)
            continue;
        if (object->m_type != HeapType_Allocated) {
            GN_ASSERT(&traceCheck, GnError, 0x1ec, s_status, (s_typeBroken, i, object, object->m_type));
        } else {
            if (reinterpret_cast<char *>(object) + object->m_size == reinterpret_cast<char *>(object->m_next) ||
                !object->m_next)
                continue;
            GN_ASSERT(&traceCheck, GnError, 0x1f5, s_status,
                      (s_sizeBroken, i, object, object->m_next, object->m_size));
        }
        const UInt8 *memory = reinterpret_cast<const UInt8 *>(object);
        for (UInt8 line = 0; line < 8; line++) {
            GN_TRACE(&traceCheck, GnError,
                     (s_memoryLine, memory, memory[0], memory[1], memory[2], memory[3], memory[4], memory[5],
                      memory[6], memory[7]));
            memory += 8;
        }
    }
}
