/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN4CGdbC1EP15CHeapManagement=0x08cb10a4 _ZN4CGdbD0Ev=0x08cb14b8 _ZN4CGdbD1Ev=0x08cb1560 _ZTV4CGdb=0x0981f1f0 _ZN25CGdbRefTableMainDirectoryC1EiiiP4CGdb=0x08cb4c50 strlen=0x0804cc08 strcmp=0x0804bcd4 */
#include "CGdb.h"
#include "CBlockIterator.h"
#include "CGdbBlobDirectory.h"
#include "CGdbRefTableMainDirectory.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *left, const char *right);

extern const CGnTraceContext traceCreate __asm__("d_0981fad0");
extern const CGnTraceContext traceClose __asm__("d_0981fadc");
extern const CGnTraceContext traceProcessInacessible __asm__("d_0981fae8");
extern const CGnTraceContext traceDestroyCGdb __asm__("d_0981faf4");
extern const CGnTraceContext traceRead_reference_index __asm__("d_0981fb24");
extern const CGnTraceContext traceRead_blob_table __asm__("d_0981fb30");
extern const CGnTraceContext traceGetLevel __asm__("d_0981fb54");
extern const CGnTraceContext traceGetLevelForScale __asm__("d_0981fb60");
extern const char s_gdbNull[] __asm__("s_0981f3b4");
extern const char s_canNotInstantiateCGdb[] __asm__("s_0981f3c0");
extern const char s_closingGDB[] __asm__("s_0981f3e8");
extern const char s_getRefCounterUnsafe1[] __asm__("s_0981f400");
extern const char s_empty[] __asm__("s_0981f3fc");
extern const char s_freedGDBLevels[] __asm__("s_0981f41c");
extern const char s_freedReftableDirectory[] __asm__("s_0981f434");
extern const char s_freedBlobDirectory[] __asm__("s_0981f450");
extern const char s_freedLoader[] __asm__("s_0981f468");
extern const char s_closedGDB[] __asm__("s_0981f478");
extern const char s_closingGDBViaProcessInacessible[] __asm__("s_0981f4a0");
extern const char s_closedGDBViaProcessInacessible[] __asm__("s_0981f4c8");
extern const char s_getRefCounterUnsafe0[] __asm__("s_0981f4fc");
extern const char s_mRefTableDirectory[] __asm__("s_0981f5c0");
extern const char s_mRefTableDirectoryNull[] __asm__("s_0981f5d8");
extern const char s_outOfHeapMemory[] __asm__("s_0981f578");
extern const char s_mBlobDirectory[] __asm__("s_0981f60c");
extern const char s_mBlobDirectoryNull[] __asm__("s_0981f620");
extern const char s_this[] __asm__("s_0981f750");
extern const char s_ebeneNrMaxEbeneEbeneEbene[] __asm__("s_0981f758");
extern const char s_gDBMainRootOkLevelsId[] __asm__("s_0981fa84");

CGdb::CGdb(CHeapManagement *management)
    : CHeapObject(5, 0), m_isOpen(0), m_left(0), m_bottom(0), m_right(0), m_top(0), m_904(0), m_databaseId(0),
      m_headerOffset(0), m_headerSize(0), m_1584(1), m_1588(1), m_1592(0), m_1594(0), m_flags(0), m_loader(0),
      m_refTableDirectory(0), m_1608(0), m_blobDirectory(0), m_attributesSize(0), m_attributeAmount(0),
      m_management(management)
{
    CGnTraceNull debug;
    CGnTraceNull debug2;
    addReference();
    m_levelAmount = 0;
    int index;
    for (index = 0; index < MaximumLevelAmount; index++)
        m_levels[index] = 0;
    m_levelZeroClusters = 0;
    for (index = 0; index < 213; index++)
        m_header[index] = 0;
    m_name[0] = 0;
    m_description[0] = 0;
    m_externalClusterAmount = 0;
    m_externalClusters[0] = 0;
}

bool CGdb::create(CHeapManagement *management, CGdbPointer &pointer)
{
    CGnTraceScope trace(&traceCreate);
    CGdb *gdb = new (management, 0) CGdb(management);
    if (!gdb) {
        GN_ASSERT(&traceCreate, GnError, 145, s_gdbNull, (s_canNotInstantiateCGdb));
        return false;
    }
    pointer.set(gdb);
    return true;
}

void CGdb::close()
{
    CGnTraceScope trace(&traceClose);
    GN_TRACE(&traceClose, GnInfo, (s_closingGDB, m_databaseId));
    m_isOpen = 0;
    if (!(getRefCounterUnsafe() <= 1))
        GN_ASSERT(&traceClose, GnError, 251, s_getRefCounterUnsafe1, (s_empty));
    m_levelAmount = 0;
    for (int level = 0; level < MaximumLevelAmount; level++) {
        if (m_levels[level]) {
            m_levels[level]->freeAll();
            m_levels[level]->release();
            m_levels[level] = 0;
        }
    }
    GN_TRACE(&traceClose, GnInfo, (s_freedGDBLevels, m_levelAmount));
    if (m_refTableDirectory) {
        m_refTableDirectory->freeAll();
        m_refTableDirectory->release();
        m_refTableDirectory = 0;
    }
    GN_TRACE(&traceClose, GnInfo, (s_freedReftableDirectory));
    if (m_blobDirectory) {
        m_blobDirectory->freeAll();
        m_blobDirectory->release();
        m_blobDirectory = 0;
    }
    GN_TRACE(&traceClose, GnInfo, (s_freedBlobDirectory));
    m_attributes.clear();
    m_attributeAmount = 0;
    m_attributesSize = 0;
    if (m_loader) {
        m_loader->release();
        m_loader = 0;
        GN_TRACE(&traceClose, GnInfo, (s_freedLoader));
    }
    GN_TRACE(&traceClose, GnInfo, (s_closedGDB));
}

void CGdb::processInacessible()
{
    CGnTraceScope trace(&traceProcessInacessible);
    if (m_isOpen) {
        GN_TRACE(&traceProcessInacessible, GnInfo, (s_closingGDBViaProcessInacessible));
        close();
        GN_TRACE(&traceProcessInacessible, GnInfo, (s_closedGDBViaProcessInacessible));
    }
}

CGdb::~CGdb()
{
    CGnTraceScope trace(&traceDestroyCGdb);
    close();
    if (!(getRefCounterUnsafe() == 0))
        GN_ASSERT(&traceDestroyCGdb, GnError, 127, s_getRefCounterUnsafe0, (s_empty));
}

int CGdb::readReferenceIndex(int refTableAmount, int offset, int size)
{
    CGnTraceScope trace(&traceRead_reference_index);
    if (!(!m_refTableDirectory))
        GN_ASSERT(&traceRead_reference_index, GnError, 921, s_mRefTableDirectory, (s_empty));
    if (m_refTableDirectory) {
        m_refTableDirectory->release();
        m_refTableDirectory = 0;
    }
    m_refTableDirectory = new (m_management, 0) CGdbRefTableMainDirectory(refTableAmount, offset, size, this);
    if (!m_refTableDirectory) {
        GN_ASSERT(&traceRead_reference_index, GnError, 932, s_mRefTableDirectoryNull, (s_outOfHeapMemory));
        return 4;
    }
    m_refTableDirectory->addReference();
    return 0;
}

int CGdb::readBlobTable(int blobAmount, int offset, int externalOffset, int size)
{
    CGnTraceScope trace(&traceRead_blob_table);
    if (!(!m_blobDirectory))
        GN_ASSERT(&traceRead_blob_table, GnError, 950, s_mBlobDirectory, (s_empty));
    if (m_blobDirectory) {
        m_blobDirectory->release();
        m_blobDirectory = 0;
    }
    m_blobDirectory = CGdbBlobDirectory::create(blobAmount, this);
    if (!m_blobDirectory) {
        GN_ASSERT(&traceRead_blob_table, GnError, 961, s_mBlobDirectoryNull, (s_outOfHeapMemory));
        return 4;
    }
    m_blobDirectory->addReference();
    if (m_blobDirectory->loadDirectory(offset, size, 0, 0))
        return 0;
    return 1;
}

CGdbLevel *CGdb::getLevel(int level)
{
    CGnTraceScope trace(&traceGetLevel);
    if (level >= 0 && level < m_levelAmount)
        return m_levels[level];
    return 0;
}

int CGdb::getLevelForScale(unsigned scale)
{
    CGnTraceScope trace(&traceGetLevelForScale);
    if (!this)
        GN_ASSERT(&traceGetLevelForScale, GnError, 1109, s_this, (s_empty));
    short lastLevel = m_levelAmount - 1;
    short level = 0;
    CGdbLevel *current;
    while (level < lastLevel && (current = getLevel(level)) && scale > current->m_scale)
        level++;
    if (!(level >= lastLevel || getLevel(level + 1)))
        GN_ASSERT(&traceGetLevelForScale, GnError, 1122, s_ebeneNrMaxEbeneEbeneEbene, (s_empty));
    return level;
}

inline int readAttribute(CBlockIterator &iterator, const char *&name, const char *&data, unsigned short &size)
{
    
    name = 0;
    data = 0;
    size = 0;
    if (iterator.m_size > 2) {
        unsigned total = iterator.readUInt16();
        name = (const char *)iterator.m_data;
        unsigned length = strlen(name) + 1;
        if (total > length) {
            iterator += length;
            data = (const char *)iterator.m_data;
            total = (unsigned short)(total - length);
            size = total;
            iterator += size;
            return 1;
        }
        return 0;
    }
    return 0;
}

int CGdb::readNextAttribute(CBlockIterator &iterator, const char *&name, const char *&data, unsigned short &size)
{
    return readAttribute(iterator, name, data, size);
}

int CGdb::readFirstAttribute(CBlockIterator &iterator, const char *&name, const char *&data, unsigned short &size)
{
    const CHeapObjectPointer &attributes = m_attributes;
    if (attributes.m_object && m_attributesSize > 2) {
        iterator.set(attributes.m_object + 1, m_attributesSize);
        return readNextAttribute(iterator, name, data, size);
    }
    name = 0;
    data = 0;
    size = 0;
    return false;
}

int CGdb::findAttribute(const char *name, const char *&data, unsigned short &size)
{
    CBlockIterator iterator(0, 0);
    const char *attribute;
    for (int found = readFirstAttribute(iterator, attribute, data, size); found;
         found = readNextAttribute(iterator, attribute, data, size)) {
        if (!strcmp(name, attribute))
            return true;
    }
    return false;
}

CGdbRefTablePointer CGdb::getRefTable(int blockIndex, int loadAndWait, int *outLayer234)
{
    if (outLayer234)
        *outLayer234 = 0;
    if (m_refTableDirectory)
        return m_refTableDirectory->getRefTable(blockIndex, loadAndWait, outLayer234);
    return CGdbRefTablePointer();
}

void CGdb::getDescription(char *description)
{
    sprintf(description, s_gDBMainRootOkLevelsId, m_isOpen, m_levelAmount, m_databaseId);
}

extern const CGnTraceContext traceRead __asm__("d_0981fb00");
extern const char s_getLoader[] __asm__("s_0981f524");

bool readFile(CGdbLoader *loader, CHeapJobQueue *queue, unsigned long long offset, int size, char *data) __asm__("FUN_08cc468c");
bool CGdb::read(unsigned offset, char *data, int size)
{
    CGnTraceScope trace(&traceRead);
    if (!getLoader())
        GN_ASSERT(&traceRead, GnError, 316, s_getLoader, (s_empty));
    if (!getLoader())
        return false;
    return readFile(getLoader(), m_management, offset, size, data);
}
