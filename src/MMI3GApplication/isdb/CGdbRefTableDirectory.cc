/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN19CGdbRefTablePointerC1ER22CHeapObjectBasePointer=0x08cb7068 _ZN19CGdbRefTablePointerC1ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cb7074 _ZN21CGdbRefTableDirectoryC1EP22CHeapObjectBasePointeriiPKcP4CGdb=0x08cb5324 _ZN21CGdbRefTableDirectoryD1Ev=0x08cb53f8 _ZN21CGdbRefTableDirectoryD0Ev=0x08cb5448 _ZTV21CGdbRefTableDirectory=0x09820618 _ZN12CGdbRefTableC1EP22CHeapObjectBasePointerccit=0x08cb5a44 _ZTV12CGdbRefTable=0x0982098c */
#include "CGdbRefTableDirectory.h"
#include "CBlockIterator.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceGetRefTable __asm__("d_09820974");
extern const char s_blockIndex0BlockIndexMNumberOfRefTables[] __asm__("s_0982081c");
extern const char s_invalidBlockIndex[] __asm__("s_09820850");
extern const char s_refTableDirectoryEntriesFromLoaded[] __asm__("s_09820934");

inline void *operator new(unsigned, void *memory)
{
    return memory;
}

CGdbRefTablePointer::CGdbRefTablePointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CGdbRefTablePointer::CGdbRefTablePointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                                         int context)
    : CHeapObjectPointer(pointer, loader, queue, context)
{
}

CGdbRefTableDirectory::CGdbRefTableDirectory(CHeapObjectBasePointer *pointer, int tableAmount, int firstTable,
                                             const char *initFrom, CGdb *gdb)
    : CHeapObject(12, pointer), m_gdb(gdb), m_numberOfRefTables(tableAmount), m_firstTable(firstTable),
      m_lowestLoaded(tableAmount), m_initFrom(initFrom)
{
    m_tables = (CGdbRefTableEntry *)(this + 1);
    for (int table = 0; table < tableAmount; table++)
        new (&m_tables[table]) CGdbRefTableEntry;
}

CGdbRefTableDirectory *CGdbRefTableDirectory::create(CHeapObjectBasePointer *pointer, int tableAmount, int firstTable,
                                                     const char *initFrom, CGdb *gdb)
{
    return new (gdb->getManagement(), tableAmount * sizeof(CGdbRefTableEntry))
        CGdbRefTableDirectory(pointer, tableAmount, firstTable, initFrom, gdb);
}

CGdbRefTableDirectory::~CGdbRefTableDirectory()
{
    for (int table = 0; table < m_numberOfRefTables; table++)
        m_tables[table].~CGdbRefTableEntry();
}

void CGdbRefTableDirectory::freeAll()
{
    for (int table = 0; table < m_numberOfRefTables; table++)
        m_tables[table].m_table.reset();
}

CGdbRefTablePointer CGdbRefTableDirectory::getRefTable(int blockIndex, int loadAndWait, int *outLayer234)
{
    if (outLayer234)
        *outLayer234 = 0;
    if (blockIndex < 0 || blockIndex >= m_numberOfRefTables) {
        GN_LIGHT_ASSERT(blockIndex >= 0 && blockIndex < m_numberOfRefTables, &traceGetRefTable, GnError, 150, s_blockIndex0BlockIndexMNumberOfRefTables,
                        (s_invalidBlockIndex, blockIndex));
        return CGdbRefTablePointer();
    }
    CGdbRefTableEntry &entry = m_tables[blockIndex];
    if (entry.m_offset == 0) {
        if (outLayer234)
            *outLayer234 = 1;
        return CGdbRefTablePointer();
    }
    if (loadAndWait)
        return CGdbRefTablePointer(entry.m_table, this, m_gdb->getManagement(), blockIndex);
    return CGdbRefTablePointer(entry.m_table);
}

void CGdbRefTableDirectory::move(CHeapObject *target)
{
    if (target) {
        for (int table = 0; table < m_numberOfRefTables; table++) {
            CHeapObject *object = m_tables[table].m_table.m_object;
            if (object)
                object->setSelfReference(&((CGdbRefTableDirectory *)target)->m_tables[table].m_table);
        }
    } else {
        for (int table = 0; table < m_numberOfRefTables; table++)
            m_tables[table].m_table.destroy();
    }
    CHeapObject::move(target);
}

void CGdbRefTableDirectory::getDescription(char *description)
{
    int loaded = 0;
    for (int table = 0; table < m_numberOfRefTables; table++) {
        if (m_tables[table].m_table.m_object)
            loaded++;
    }
    if (description)
        sprintf(description, s_refTableDirectoryEntriesFromLoaded, m_numberOfRefTables, m_firstTable, loaded);
}

extern const CGnTraceContext traceOnLoaded __asm__("d_09820968");
extern const char s_jobOk[] __asm__("s_098206f4");
extern const char s_jobStatusNotOk[] __asm__("s_09820700");
extern const char s_nothingLoaded[] __asm__("s_09820714");
extern const char s_mInitFrom[] __asm__("s_09820724");

void CGdbRefTableDirectory::onLoaded(CHeapJobBase *job)
{
    CGnTraceScope trace(&traceOnLoaded);
    if (!job->m_error)
        GN_ASSERT(&traceOnLoaded, GnError, 81, s_jobOk, (s_jobStatusNotOk));
    if (!m_initFrom)
        GN_ASSERT(&traceOnLoaded, GnError, 88, s_mInitFrom, (s_nothingLoaded));
    if (m_initFrom) {
        CBlockIterator iterator(m_initFrom, 0);
        for (int index = 0; index < m_numberOfRefTables; index++) {
            if (job->m_error) {
                unsigned tables = (unsigned)m_tables;
                CGdbRefTableEntry *entry = (CGdbRefTableEntry *)(index * sizeof(CGdbRefTableEntry) + tables);
                iterator >> entry->m_offset;
                iterator >> m_tables[index].m_size;
            } else {
                m_tables[index].m_offset = 0;
                m_tables[index].m_size = 0;
            }
        }
        m_initFrom = 0;
    }
}
