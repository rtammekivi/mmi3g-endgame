/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN13CGdbBlobEntryC1Ev=0x08cb7028 _ZN13CGdbBlobEntryD1Ev=0x08cb7044 _ZN8CGdbBlobC1ER13CGdbBlobEntry=0x08cb0e20 _ZN15CGdbBlobPointerC1ER22CHeapObjectBasePointer=0x08cb7010 _ZN15CGdbBlobPointerC1ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cb701c _ZN17CGdbBlobDirectoryC1EiP4CGdb=0x08cb07c0 _ZN17CGdbBlobDirectoryD1Ev=0x08cb086c _ZN17CGdbBlobDirectoryD0Ev=0x08cb08bc _ZTV17CGdbBlobDirectory=0x0981ee48 _ZThn28_N17CGdbBlobDirectory4loadEP22CHeapObjectBasePointerPv=0x08cb0c40 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CGdbBlobDirectory.h"
#include "CDataBuffer.h"
#include "CBlockIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetBlob __asm__("d_0981f11c");
extern const CGnTraceContext traceLoadObject __asm__("d_0981f128");
extern const char s_blobnr0BlobnrMNumberOfBlobs[] __asm__("s_0981ef88");
extern const char s_invalidBlobIndex[] __asm__("s_0981efb0");
extern const char s_basePtrBteMBlob[] __asm__("s_0981f01c");
extern const char s_invalidParameters[] __asm__("s_0981f034");
extern const char s_job[] __asm__("s_0981f05c");
extern const char s_noJobAllocated[] __asm__("s_0981f048");

inline void *operator new(unsigned, void *memory)
{
    return memory;
}

CGdbBlobPointer::CGdbBlobPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CGdbBlobPointer::CGdbBlobPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                                 int context)
    : CHeapObjectPointer(pointer, loader, queue, context)
{
}

CGdbBlobDirectory *CGdbBlobDirectory::create(int blobAmount, CGdb *gdb)
{
    return new (gdb->getManagement(), blobAmount * sizeof(CGdbBlobEntry)) CGdbBlobDirectory(blobAmount, gdb);
}

CGdbBlobDirectory::CGdbBlobDirectory(int blobAmount, CGdb *gdb)
    : CHeapObject(12, 0), m_gdb(gdb), m_numberOfBlobs(blobAmount), m_internalBlobs(blobAmount)
{
    m_blobs = (CGdbBlobEntry *)(this + 1);
    for (int blob = 0; blob < blobAmount; blob++)
        new (&m_blobs[blob]) CGdbBlobEntry;
}

CGdbBlobDirectory::~CGdbBlobDirectory()
{
    for (int blob = 0; blob < m_numberOfBlobs; blob++)
        m_blobs[blob].~CGdbBlobEntry();
}

void CGdbBlobDirectory::freeAll()
{
    for (int blob = 0; blob < m_numberOfBlobs; blob++)
        m_blobs[blob].m_blob.destroy();
}

CGdbBlobPointer CGdbBlobDirectory::getBlob(int blobIndex, int loadAndWait)
{
    CGnTraceScope trace(&traceGetBlob);
    if (blobIndex < 0 || blobIndex >= m_numberOfBlobs) {
        if (!(blobIndex >= 0 && blobIndex < m_numberOfBlobs))
            GN_ASSERT(&traceGetBlob, GnError, 160, s_blobnr0BlobnrMNumberOfBlobs, (s_invalidBlobIndex));
        CGnTraceNull scope;
        return CGdbBlobPointer();
    }
    CGdbBlobEntry &entry = m_blobs[(short)blobIndex];
    if (entry.m_offset == 0) {
        CGnTraceNull scope;
        return CGdbBlobPointer();
    }
    if (loadAndWait) {
        CGdbBlobPointer blob(entry.m_blob, this, m_gdb->getManagement(), blobIndex);
        return blob;
    }
    CGdbBlobPointer blob(entry.m_blob);
    return blob;
}

int CGdbBlobDirectory::load(CHeapObjectBasePointer *pointer, void *blobIndex)
{
    CGnTraceScope trace(&traceLoadObject);
    CGdbBlobEntry &entry = m_blobs[(int)blobIndex];
    if (pointer != &entry.m_blob)
        GN_ASSERT(&traceLoadObject, GnError, 197, s_basePtrBteMBlob, (s_invalidParameters));
    if (!m_gdb->getLoader()->isAvailable(entry.m_offset, entry.m_size))
        return false;
    int loaded = 0;
    CGdbBlob *blob = new (m_gdb->getManagement(), entry.m_size) CGdbBlob(entry);
    if (blob) {
        blob->addReference();
        CHeapJobBase *job = createLoadJob(m_gdb->getLoader(), entry.m_offset, entry.m_size, blob->getData());
        if (job) {
            loaded = pointer->startLoading(job, m_gdb->getManagement(), blob);
            if (loaded) {
                loaded = pointer->waitForLoading(m_gdb->getManagement());
                pointer->lock();
            } else {
                blob->release();
            }
        } else {
            GN_ASSERT(&traceLoadObject, GnError, 231, s_job, (s_noJobAllocated));
            blob->release();
        }
    }
    return loaded;
}

int CGdbBlobDirectory::findBlob(int type, int startAfter) const
{
    for (int i = startAfter + 1; i >= 0 && i < m_numberOfBlobs; i++) {
        if (m_blobs[i].m_type == type)
            return i;
    }
    return -1;
}

extern const CGnTraceContext traceLoadDirectory __asm__("d_0981f110");
extern const char s_isExternal[] __asm__("s_0981ef08");
extern const char s_notSupported[] __asm__("s_0981ef14");

static inline void readValue(unsigned &value, CBlockIterator &iterator)
{
    value = iterator.readUInt32();
}

static inline void readValue(int &value, CBlockIterator &iterator)
{
    value = iterator.readUInt32();
}

bool CGdbBlobDirectory::loadDirectory(int offset, int size, int isExternal, int firstBlob)
{
    enum { MaximumPart = 64000 };
    CGnTraceScope trace(&traceLoadDirectory);
    if (isExternal)
        GN_ASSERT(&traceLoadDirectory, GnError, 85, s_isExternal, (s_notSupported));
    m_directoryOffset = offset;
    m_directorySize = size;
    CDataBuffer buffer(0);
    if (!buffer.allocate(size))
        return false;
    char *data = buffer.getData();
    int remaining = size;
    int position = offset;
    while (remaining > MaximumPart) {
        if (!m_gdb->read(position, data, MaximumPart))
            return false;
        remaining -= MaximumPart;
        position += MaximumPart;
        data += MaximumPart;
    }
    if (!m_gdb->read(position, data, remaining))
        return false;
    int blob;
    CBlockIterator iterator(buffer.getData(), 0);
    for (blob = firstBlob; blob < m_numberOfBlobs; blob++) {
        new (&m_blobs[blob]) CGdbBlobEntry;
        readValue(m_blobs[blob].m_offset, iterator);
        readValue(m_blobs[blob].m_size, iterator);
        readValue(m_blobs[blob].m_type, iterator);
        readValue(m_blobs[blob].m_subType, iterator);
        readValue(m_blobs[blob].m_16, iterator);
        readValue(m_blobs[blob].m_20, iterator);
        readValue(m_blobs[blob].m_24, iterator);
        readValue(m_blobs[blob].m_28, iterator);
    }
    if (isExternal)
        m_internalBlobs = firstBlob;
    else
        m_internalBlobs = m_numberOfBlobs;
    return true;
}
