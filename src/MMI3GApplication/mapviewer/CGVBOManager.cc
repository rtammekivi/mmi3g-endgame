/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CHBMapEntryIjP10SGVBOEntryEC1ERKjRKS1_=0x093c3710 _ZN11CHBMapEntryIjP10SGVBOEntryEC1Ev=0x093c3db0 _ZN11CHBMapEntryIjP10SGVBOEntryED1Ev=0x093c3726 _ZN12CGVBOManagerC1Eiii=0x093c4088 _ZN12CGVBOManagerD0Ev=0x093c4f84 _ZN12CGVBOManagerD1Ev=0x093c4ff4 _ZN13CHBSortedListI11CHBMapEntryIjP10SGVBOEntryE17CHBCompareEntriesIS3_14CHBCompareKeysIjEEE12insertSortedERKS3_=0x093c48a8 _ZN7CHBListI11CHBMapEntryIjP10SGVBOEntryEE6removeEii=0x093c45e0 _ZN7CHBListI11CHBMapEntryIjP10SGVBOEntryEE6resizeEiRKS3_=0x093c4dcc _ZN7CHBListIP10SGVBOEntryE6insertEiiPKS1_=0x093c4190 _ZN7CHBListIP10SGVBOEntryE6removeEii=0x093c3864 _ZN7CHBListIP10SGVBOEntryE6resizeEiRKS1_=0x093c3d44 _ZN7CHBListIP10SGVBOEntryEC1Ev=0x093c3408 _ZN7CHBListIP10SGVBOEntryED1Ev=0x093c35d4 _ZN7CHBListIP10SGVBOEntryEixEi=0x093c3830 _ZN7CHBListIS_IP10SGVBOEntryEE6resizeEiRKS2_=0x093c4004 _ZN7CHBListIS_IP10SGVBOEntryEEC1Ev=0x093c3654 _ZN7CHBListIS_IP10SGVBOEntryEED1Ev=0x093c35fc _ZN7CHBListIS_IP10SGVBOEntryEEixEi=0x093c37f8 _ZN8CGVBOMapC1Ev=0x093c3e38 _ZN8CGVBOMapD1Ev=0x093c3dfc _ZNK13CHBSortedListI11CHBMapEntryIjP10SGVBOEntryE17CHBCompareEntriesIS3_14CHBCompareKeysIjEEE4findERKS3_=0x093c4398 _ZNK7CHBListI11CHBMapEntryIjP10SGVBOEntryEEixEi=0x093c38fc _ZNK7CHBListIP10SGVBOEntryEixEi=0x093c378c _ZNK7CHBListIS_IP10SGVBOEntryEEixEi=0x093c37c0 _ZTV12CGVBOManager=0x09a26ea0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SGVBOEntryC1Ev=0x093c33c4 glGetError=0x0804b28c memcpy=0x08049910 __sdivsi3_i4=0x08048e3c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGVBOManager.h"
#include "CGGMemTracker.h"

enum {
    GL_ARRAY_BUFFER = 0x8892,
    GL_BUFFER_SIZE = 0x8764,
    GL_DYNAMIC_DRAW = 0x88e8
};

extern "C" int glGetError();
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

extern void (*glBindBuffer)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glBufferData)(unsigned target, int size, const void *data, unsigned usage) __asm__("d_09a5af74");
extern void (*glBufferSubData)(unsigned target, int offset, int size, const void *data) __asm__("d_09a5af70");
extern void (*glDeleteBuffers)(int amount, const unsigned *buffers) __asm__("d_09a5af6c");
extern void (*glGenBuffers)(int amount, unsigned *buffers) __asm__("d_09a5af68");
extern void (*glGetBufferParameteriv)(unsigned target, unsigned name, int *value) __asm__("d_09a5af64");

struct SGVBOGroupRange {
    int m_first;
    int m_last;
};

extern SGVBOGroupRange groupRange __asm__("d_09da9c50");
extern CGGMemTracker memTracker __asm__("d_09d0b444");

extern const CHBTraceInfo traceDump __asm__("d_09da9c58");
extern const CHBTraceInfo traceRemoveFreeBuffer __asm__("d_09da9c64");
extern const CHBTraceInfo traceClear __asm__("d_09da9ca0");
extern const CHBTraceInfo traceLoad __asm__("d_09da9cac");
extern const CHBTraceInfo traceUnbind __asm__("d_09da9cb8");
extern const CHBTraceInfo traceBind __asm__("d_09da9cc4");
extern const CHBTraceInfo traceFree __asm__("d_09da9cd0");
extern const CHBTraceInfo traceAlloc __asm__("d_09da9cdc");

extern const char loadParameters[] __asm__("s_09a26eb0");
extern const char loadingToVbo[] __asm__("s_09a26ecc");
extern const char errorBeforeLoad[] __asm__("s_09a26ef0");
extern const char errorAtBufferSubData[] __asm__("s_09a26f08");
extern const char vboSize[] __asm__("s_09a26f28");
extern const char exceedsBuffer[] __asm__("s_09a26f3c");
extern const char noBufferBound[] __asm__("s_09a26f5c");
extern const char fileName[] __asm__("s_09a26f6c");
extern const char freeInGroup[] __asm__("s_09a26f80");
extern const char freeEntry[] __asm__("s_09a26fac");
extern const char allocatedHeader[] __asm__("s_09a26fbc");
extern const char allocatedEntry[] __asm__("s_09a26fe4");
extern const char vboHeader[] __asm__("s_09a26ff8");
extern const char vboEntry[] __asm__("s_09a2701c");
extern const char vboSummary[] __asm__("s_09a2702c");
extern const char freeBufferNotFound[] __asm__("s_09a2707c");
extern const char bindingToVbo[] __asm__("s_09a270b8");
extern const char errorAtBindBuffer[] __asm__("s_09a270d8");
extern const char alreadyBound[] __asm__("s_09a270f4");
extern const char bufferNotFound[] __asm__("s_09a2710c");
extern const char freeingBuffer[] __asm__("s_09a27120");
extern const char allocatingBytes[] __asm__("s_09a27134");
extern const char foundFreeEntry[] __asm__("s_09a27148");
extern const char exceedsBlockSize[] __asm__("s_09a27190");
extern const char errorBeforeGenBuffers[] __asm__("s_09a271cc");
extern const char allocatingVbo[] __asm__("s_09a271ec");
extern const char errorAtBufferData[] __asm__("s_09a27210");
extern const char errorAtGenBuffers[] __asm__("s_09a2722c");
extern const char exceedsMemoryLimit[] __asm__("s_09a27248");
extern const char allocatedBytes[] __asm__("s_09a2727c");
extern const char zeroSize[] __asm__("s_09a2729c");

CGVBOManager::CGVBOManager(int cacheSize, int blockSize, int memoryLimit)
    : m_bound(&m_none), m_cacheSize(roundUpToWord(cacheSize)), m_blockSize(roundUpToWord(blockSize)), m_memory(0),
      m_memoryLimit(memoryLimit), m_defaultVbo(0)
{
    m_free.resize(groupRange.m_last - groupRange.m_first + 1, CGVBOFreeList());
}

CGVBOManager::~CGVBOManager()
{
    clear();
    if (m_defaultVbo) {
        glDeleteBuffers(1, &m_defaultVbo);
        m_defaultVbo = 0;
    }
}

unsigned CGVBOManager::alloc(int size)
{
    CHBTrace trace(&traceAlloc);
    unsigned buffer = 0;
    if (size > 0) {
        trace.info(allocatingBytes, size);
        size = roundUpToWord(size);
        SGVBOEntry *entry = 0;
        for (int group = getGroup(size); group < m_free.count() && !entry; group++) {
            CGVBOFreeList &list = m_free[group];
            for (int i = 0; i < list.count(); i++) {
                SGVBOEntry *candidate = list[i];
                if (!candidate) {
                    hbAssertFailed(110, fileName);
                } else if (candidate->m_size >= size) {
                    entry = candidate;
                    list.remove(i, i);
                    trace.info(foundFreeEntry, entry->m_vbo, entry->m_offset, entry->m_size, entry->m_previous, entry,
                               entry->m_next);
                    break;
                }
            }
        }
        if (!entry) {
            int vboSize = m_vbos.count() == 0 ? m_cacheSize : m_blockSize;
            if (vboSize < size) {
                trace.warning(exceedsBlockSize, size, vboSize);
                vboSize = size;
            }
            if (!m_memoryLimit || m_memory + vboSize <= m_memoryLimit) {
                int error = glGetError();
                if (error)
                    trace.error(errorBeforeGenBuffers, glErrorName(error));
                unsigned vbo = 0;
                glGenBuffers(1, &vbo);
                error = glGetError();
                if (!error) {
                    trace.info(allocatingVbo, vbo, vboSize);
                    dump();
                    memTracker.setBuffer(vbo);
                    glBindBuffer(GL_ARRAY_BUFFER, vbo);
                    memTracker.allocMglBufferDataOES(vboSize);
                    glBufferData(GL_ARRAY_BUFFER, vboSize, 0, GL_DYNAMIC_DRAW);
                    m_memory += vboSize;
                    error = glGetError();
                    if (!error) {
                        entry = new SGVBOEntry;
                        if (!m_vbos.add(vbo, entry)) {
                            hbAssertFailed(157, fileName);
                            delete entry;
                            entry = 0;
                        } else {
                            entry->m_vbo = vbo;
                            entry->m_offset = 0;
                            entry->m_size = vboSize;
                        }
                    } else {
                        trace.error(errorAtBufferData, glErrorName(error));
                    }
                } else {
                    trace.error(errorAtGenBuffers, glErrorName(error));
                }
            } else {
                trace.warning(exceedsMemoryLimit, vboSize, m_memoryLimit, m_memory + vboSize - m_memoryLimit);
            }
        } else {
            glBindBuffer(GL_ARRAY_BUFFER, entry->m_vbo);
        }
        m_bound = entry ? entry : &m_none;
        if (entry) {
            SGVBOEntry *allocated = entry;
            entry = new SGVBOEntry(*allocated);
            allocated->m_size = size;
            allocated->m_isFree = 0;
            entry->m_size -= size;
            entry->m_offset += size;
            if (entry->m_size > 0) {
                allocated->m_next = entry;
                entry->m_previous = allocated;
                if (entry->m_next)
                    entry->m_next->m_previous = entry;
                addFreeBuffer(entry);
            } else {
                delete entry;
            }
            buffer = getFreeId();
            m_buffers.add(buffer, allocated);
            trace.info(allocatedBytes, size, buffer);
        }
        trace.isEnabled(8);
    } else {
        trace.warning(zeroSize);
    }
    return buffer;
}

int CGVBOManager::getFreeId() const
{
    int id = 1;
    if (m_buffers.count() > 0) {
        id = m_buffers.at(m_buffers.count() - 1).m_key;
        if (id != -1) {
            id++;
        } else {
            id = 1;
            int i = 0;
            while (i < m_buffers.count() && m_buffers.at(i).m_key == id) {
                i++;
                id++;
            }
        }
    }
    return id;
}

void CGVBOManager::free(unsigned buffer)
{
    CHBTrace trace(&traceFree);
    trace.info(freeingBuffer, buffer);
    int index = m_buffers.find(hbMapEntry<unsigned, SGVBOEntry *>(buffer, 0));
    if (index >= 0) {
        SGVBOEntry *entry = m_buffers.at(index).m_value;
        if (!entry) {
            hbAssertFailed(241, fileName);
        } else {
            entry->m_isFree = 1;
            addFreeBuffer(entry);
        }
        m_buffers.remove(index, index);
    } else {
        trace.error(bufferNotFound, buffer);
    }
}

void CGVBOManager::addFreeBuffer(SGVBOEntry *entry)
{
    if (!entry) {
        hbAssertFailed(256, fileName);
        return;
    }
    SGVBOEntry *previous = entry->m_previous;
    if (previous && previous->m_isFree) {
        if (previous->m_offset + previous->m_size != entry->m_offset)
            hbAssertFailed(263, fileName);
        removeFreeBuffer(previous);
        previous->m_size += entry->m_size;
        previous->m_next = entry->m_next;
        if (previous->m_next)
            previous->m_next->m_previous = previous;
        delete entry;
        entry = previous;
    }
    SGVBOEntry *next = entry->m_next;
    if (next && next->m_isFree) {
        if (entry->m_offset + entry->m_size != next->m_offset)
            hbAssertFailed(279, fileName);
        removeFreeBuffer(next);
        entry->m_size += next->m_size;
        entry->m_next = next->m_next;
        if (entry->m_next)
            entry->m_next->m_previous = entry;
        delete next;
    }
    int group = getGroup(entry->m_size);
    CGVBOFreeList &list = m_free[group];
    list.insert(list.count(), 1, &entry);
}

void CGVBOManager::removeFreeBuffer(SGVBOEntry *entry)
{
    bool isFound = false;
    CHBTrace trace(&traceRemoveFreeBuffer);
    int group = getGroup(entry->m_size);
    CGVBOFreeList &list = m_free[group];
    for (int i = 0; i < list.count(); i++) {
        SGVBOEntry *candidate = list[i];
        if (!candidate) {
            hbAssertFailed(306, fileName);
        } else if (candidate->m_vbo == entry->m_vbo && candidate->m_offset == entry->m_offset) {
            list.remove(i, i);
            isFound = true;
            break;
        }
    }
    if (!isFound) {
        hbAssertFailed(313, fileName);
        trace.error(freeBufferNotFound, entry, entry->m_vbo, entry->m_offset, entry->m_size, entry->m_isFree);
        dump();
    }
}

void CGVBOManager::bind(unsigned buffer)
{
    CHBTrace trace(&traceBind);
    int index = m_buffers.find(hbMapEntry<unsigned, SGVBOEntry *>(buffer, 0));
    if (index >= 0) {
        SGVBOEntry *entry = m_buffers.at(index).m_value;
        unsigned vbo;
        if (entry) {
            vbo = entry->m_vbo;
        } else {
            hbAssertFailed(327, fileName);
            vbo = 0;
        }
        if (m_bound->m_vbo != vbo) {
            trace.info(bindingToVbo, vbo, buffer);
            glBindBuffer(GL_ARRAY_BUFFER, vbo);
            int error = glGetError();
            if (error)
                trace.error(errorAtBindBuffer, glErrorName(error));
        } else {
            trace.info(alreadyBound, vbo);
        }
        m_bound = entry;
    } else {
        trace.error(bufferNotFound, buffer);
        if (!m_defaultVbo)
            glGenBuffers(1, &m_defaultVbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_defaultVbo);
    }
}

void CGVBOManager::unbind()
{
    CHBTrace trace(&traceUnbind);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    m_bound = &m_none;
}

void CGVBOManager::load(int offset, int size, const void *data)
{
    CHBTrace trace(&traceLoad);
    trace.info(loadParameters, offset, size, data);
    if (m_bound->m_vbo) {
        trace.info(loadingToVbo, m_bound->m_vbo, m_bound->m_offset);
        if (offset + size <= m_bound->m_size) {
            int error = glGetError();
            if (error)
                trace.error(errorBeforeLoad, glErrorName(error));
            glBufferSubData(GL_ARRAY_BUFFER, offset + m_bound->m_offset, size, data);
            error = glGetError();
            if (error) {
                trace.error(errorAtBufferSubData, glErrorName(error));
                int actualSize = 0;
                glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &actualSize);
                trace.error(vboSize, actualSize);
            }
        } else {
            trace.error(exceedsBuffer, m_bound->m_size);
        }
    } else {
        trace.error(noBufferBound);
    }
}

void CGVBOManager::clear()
{
    CHBTrace trace(&traceClear);
    dump();
    unbind();
    for (int i = 0; i < m_vbos.count(); i++) {
        memTracker.freeMglDeleteBuffersOES(1, (const int *)&m_vbos.at(i).m_key);
        glDeleteBuffers(1, &m_vbos.at(i).m_key);
        SGVBOEntry *entry = m_vbos.at(i).m_value;
        while (entry) {
            SGVBOEntry *next = entry->m_next;
            delete entry;
            entry = next;
        }
    }
    for (int i = 0; i < m_free.count(); i++)
        m_free[i].resize(0, 0);
    m_vbos.removeAll();
    m_buffers.removeAll();
    m_memory = 0;
}

int CGVBOManager::getGroup(int size) const
{
    int group = groupRange.m_first;
    while (group < groupRange.m_last && 1 << group < size)
        group++;
    return group - groupRange.m_first;
}

template <class T> static inline const T &at(const CHBList<T> &list, int index)
{
    return list[index];
}

void CGVBOManager::dump() const
{
    CHBTrace trace(&traceDump);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < m_free.count(); i++) {
            if (m_free[i].count()) {
                trace.info(freeInGroup, i);
                for (int j = 0; j < m_free[i].count(); j++)
                    trace.info(freeEntry, at(m_free[i], j)->m_vbo, at(m_free[i], j)->m_offset, at(m_free[i], j)->m_size,
                               at(m_free[i], j));
            }
        }
        trace.info(allocatedHeader);
        for (int i = 0; i < m_buffers.count(); i++)
            trace.info(allocatedEntry, m_buffers.at(i).key(), m_buffers.at(i).value()->vbo(),
                       m_buffers.at(i).value()->offset(), m_buffers.at(i).value()->size(), m_buffers.at(i).value());
        for (int i = 0; i < m_vbos.count(); i++) {
            trace.info(vboHeader, m_vbos.at(i).key());
            int fragments = 0;
            int size = 0;
            int freeFragments = 0;
            int freeSize = 0;
            for (const SGVBOEntry *entry = m_vbos.at(i).value(); entry; entry = entry->m_next) {
                fragments++;
                trace.info(vboEntry, entry->m_offset, entry->m_size, entry->m_isFree, entry);
                if (entry->m_isFree) {
                    freeFragments++;
                    freeSize += entry->m_size;
                }
                size += entry->m_size;
            }
            trace.info(vboSummary, m_vbos.at(i).key(), freeSize, size, freeFragments, fragments,
                       freeFragments * 800 / size);
        }
    }
}
