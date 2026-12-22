/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN28CGdbRefTableDirectoryPointerC1Ev=0x08cb4c2c _ZN28CGdbRefTableDirectoryPointerC1ER22CHeapObjectBasePointer=0x08cb4c34 _ZN28CGdbRefTableDirectoryPointerC1ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cb4c40 _ZN25CGdbRefTableMainDirectoryC1EiiiP4CGdb=0x08cb4c50 _ZN25CGdbRefTableMainDirectoryD1Ev=0x08cb4cc0 _ZN25CGdbRefTableMainDirectoryD0Ev=0x08cb4d2c _ZTV25CGdbRefTableMainDirectory=0x09820344 */
#include "CGdbRefTableMainDirectory.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetRefTable __asm__("d_09820600");
extern const char s_blocknr0BlocknrMNumberOfRefTables[] __asm__("s_09820458");
extern const char s_invalidBlockNumber[] __asm__("s_09820488");
extern const char s_dirIndex256[] __asm__("s_098204bc");
extern const char s_directoryIndexOverflow[] __asm__("s_098204a0");

CGdbRefTableDirectoryPointer::CGdbRefTableDirectoryPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CGdbRefTableDirectoryPointer::CGdbRefTableDirectoryPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader,
                                                           CHeapJobQueue *queue, int context)
    : CHeapObjectPointer(pointer, loader, queue, context)
{
}

CGdbRefTableMainDirectory::CGdbRefTableMainDirectory(int refTableAmount, int offset, int size, CGdb *gdb)
    : CHeapObject(13, 0), m_gdb(gdb), m_numberOfRefTables(refTableAmount), m_offset(offset), m_size(size)
{
}

CGdbRefTableMainDirectory::~CGdbRefTableMainDirectory()
{
    for (int directory = 0; directory < UsedDirectoryAmount; directory++)
        m_directories[directory].~CHeapObjectBasePointer();
}

CGdbRefTableDirectoryPointer CGdbRefTableMainDirectory::getDirectory(int directoryIndex, int loadAndWait)
{
    if (directoryIndex < 0 || directoryIndex * TablesPerDirectory >= m_numberOfRefTables)
        return CGdbRefTableDirectoryPointer();
    if (loadAndWait) {
        CGdbRefTableDirectoryPointer directory(m_directories[directoryIndex], this, m_gdb->getManagement(), directoryIndex);
        return directory;
    }
    CGdbRefTableDirectoryPointer directory(m_directories[directoryIndex]);
    return directory;
}

void CGdbRefTableMainDirectory::getDirectoryRange(int directoryIndex, int *offset, int *size, int *tableAmount)
{
    *tableAmount = TablesPerDirectory;
    if (directoryIndex * TablesPerDirectory + TablesPerDirectory > m_numberOfRefTables)
        *tableAmount = m_numberOfRefTables - directoryIndex * TablesPerDirectory;
    *offset = m_offset + directoryIndex * TablesPerDirectory * 8;
    *size = *tableAmount * 8;
}

CGdbRefTablePointer CGdbRefTableMainDirectory::getRefTable(int blockIndex, int loadAndWait, int *outLayer234)
{
    CGnTraceScope trace(&traceGetRefTable);
    if (outLayer234)
        *outLayer234 = 0;
    if (!(blockIndex >= 0 && blockIndex < m_numberOfRefTables))
        GN_ASSERT(&traceGetRefTable, GnError, 181, s_blocknr0BlocknrMNumberOfRefTables, (s_invalidBlockNumber));
    if (blockIndex >= 0 && blockIndex < m_numberOfRefTables) {
        int directoryIndex = blockIndex >> 8;
        if (!(directoryIndex < MaximumDirectoryAmount))
            GN_ASSERT(&traceGetRefTable, GnError, 185, s_dirIndex256, (s_directoryIndexOverflow));
        if (directoryIndex < MaximumDirectoryAmount) {
            CGdbRefTableDirectoryPointer directory = getDirectory(directoryIndex, loadAndWait);
            if (directory.isValid())
                return directory->getRefTable(blockIndex & 0xff, loadAndWait, outLayer234);
        }
    }
    return CGdbRefTablePointer();
}

void CGdbRefTableMainDirectory::freeAll()
{
    for (int index = 0; index < UsedDirectoryAmount; index++) {
        CGdbRefTableDirectoryPointer directory = getDirectory(index, 0);
        if (directory.isValid())
            directory->freeAll();
        m_directories[index].reset();
    }
}
