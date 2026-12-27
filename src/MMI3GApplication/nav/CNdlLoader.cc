/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CNdlHeapC1EPcjii=0x080b76b4 _ZN8CNdlHeapC1Ejii=0x080b75d4 _ZN8CNdlHeapD1Ev=0x080b7730 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#pragma interface
#include "CNavTrace.h"

extern const char s_heapReady[] __asm__("s_09425f78");

inline void *operator new(unsigned int, void *place)
{
    return place;
}

class CNdlHeap {
public:
    CNdlHeap(char *start, unsigned int size, int blockCount, int isShared);
    CNdlHeap(unsigned int size, int blockCount, int isShared);
    ~CNdlHeap();
    int isValid() __asm__("FUN_080b75b4");
    int startRecovery(int option) __asm__("FUN_080b77ac");
    int finishRecovery() __asm__("FUN_080b77e4");
    char *save() __asm__("FUN_080b7be0");

private:
    int m_values[89];
};

class CNdlDatabase {
public:
    void setLoaded() __asm__("FUN_080b6ef0");
    void unlock() __asm__("FUN_080b6ffc");
};

class CLitDatabase : public CNdlDatabase {
public:
    int recover(int option) __asm__("FUN_08cc5794");
};

class CXacDatabase : public CNdlDatabase {
public:
    int recover(int option) __asm__("FUN_08cf1e84");
};

struct CNdlRegion {
    unsigned int m_magic;
    int m_checksum;
    char *m_start;
    int m_value;
    CLitDatabase *m_lit;
    CXacDatabase *m_xacdb;
    char m_heap[356];
    char m_data[1];
};

struct CHeapOptions {
    int m_values[47];
    unsigned int m_heapSize;
};

int getSharedRegion(int id, CNdlRegion **region, unsigned int *size) __asm__("FUN_08e82a30");
char *alignAddress(char *address, int alignment) __asm__("FUN_082360f4");
void stopLoader() __asm__("FUN_0823610c");
void initNdlTypes() __asm__("FUN_080b79c0");
void initNdlFiles() __asm__("FUN_080b57bc");

int stopHeap(int option) __asm__("FUN_080b7a00");
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
int sleepMilliseconds(int milliseconds) __asm__("FUN_08e880d8");
int isPowerDown() __asm__("FUN_08ec965c");
void raisePriority(int priority) __asm__("FUN_08ec969c");
unsigned int getListenerCount() __asm__("FUN_082362d4");

class CNdlJobQueue;
CNdlJobQueue *getJobQueue() __asm__("FUN_08235f4c");

struct CLitVersion {
    int m_values[2];
};

struct CLitStorage;
CLitDatabase *openLit(CLitStorage *storage, CNdlHeap *heap, int *error, CLitVersion version) __asm__("FUN_08cc4f58");
CXacDatabase *openXacdb(CNdlHeap *heap, CNdlJobQueue *queue) __asm__("FUN_08cf4014");

class CNdlThread {
public:
    int getState() __asm__("FUN_08235f34");
};

class CNdlMutex {
public:
    void unlock() __asm__("FUN_080b68b8");
};

class CNdlListener {
public:
    virtual void started();
    virtual void stopped();
};

enum { STARTED = 2, STOPPING = 3, REGION_MAGIC = 0xabcdef00 };

extern CLitStorage litStorage __asm__("d_09bde22c");
extern const CLitVersion litVersion __asm__("d_09425d54");
extern CNdlThread *volatile loaderThread __asm__("d_09a32a80");
extern CNdlListener *listeners[] __asm__("d_09bdeb1c");
extern CNdlMutex heapMutex __asm__("d_09a6c170");
extern const CNavTraceChannel ndlError __asm__("d_09bf0000");
extern const CNavTraceChannel ndlWarning __asm__("d_09bf0010");
extern const char s_heap[] __asm__("s_09425cb4");
extern const char s_file[] __asm__("s_09425cbc");
extern const char s_litOpened[] __asm__("s_09425d0c");
extern const char s_litFailed[] __asm__("s_09425d18");
extern const char s_xacdbOpened[] __asm__("s_09425d2c");
extern const char s_xacdbFailed[] __asm__("s_09425d3c");
extern const char s_shuttingDown[] __asm__("s_09425d80");
extern const char s_heapSet[] __asm__("s_09425d9c");
extern const char s_shutDown[] __asm__("s_09425da8");
extern const char s_waitForPower[] __asm__("s_09425dc0");
extern const char s_magic[] __asm__("s_09425dec");
extern const char s_checksum[] __asm__("s_09425e10");
extern const char s_noRegion[] __asm__("s_09425e34");
extern const char s_normalStartup[] __asm__("s_09425e60");
extern const char s_recovering[] __asm__("s_09425e94");
extern const char s_moved[] __asm__("s_09425ecc");
extern const char s_recovered[] __asm__("s_09425f20");
extern const char s_recoveryFailed[] __asm__("s_09425f54");

extern CHeapOptions heapOptions __asm__("d_0987496c");

class CNdlLoader {
public:
    void initHeap() __asm__("FUN_0823674c");
    int useSharedHeap(char *start, unsigned int size) __asm__("FUN_08236550");
    int openDatabases() __asm__("FUN_08236158");
    void shutdown() __asm__("FUN_08236360");
    int isReady() __asm__("FUN_0823613c");
    int getChecksum() __asm__("FUN_08236300");

private:
    int isRegionValid()
    {
        if (m_region) {
            if (m_region->m_magic != REGION_MAGIC) {
                navTrace(ndlWarning, s_magic, m_region->m_magic, REGION_MAGIC);
                return 0;
            }
            int checksum = getChecksum();
            if (m_region->m_checksum != checksum) {
                navTrace(ndlWarning, s_checksum, m_region->m_checksum, checksum);
                return 0;
            }
        } else {
            navTrace(ndlWarning, s_noRegion);
            return 0;
        }
        return 1;
    }

    int m_value;
    int m_state;
    CNdlRegion *m_region;
    CNdlHeap *m_heap;
    int m_value2;
    CLitDatabase *m_lit;
    CXacDatabase *m_xacdb;
};

static inline int isStopping(CNdlThread *thread)
{
    int state = thread->getState();
    return (state == 3) | (state == 5);
}

int CNdlLoader::openDatabases()
{
    if (!m_heap)
        assertFailed(s_heap, s_file, 0, 346);
    if (!isReady())
        return 0;
    while (!loaderThread)
        sleepMilliseconds(10);
    CLitDatabase *lit = 0;
    CNdlThread *thread = loaderThread;
    int error = 0;
    if (m_lit)
        m_lit->unlock();
    lit = openLit(&litStorage, m_heap, &error, litVersion);
    m_lit = lit;
    if (!error) {
        navTrace(ndlTrace, s_litOpened);
    } else {
        if (isStopping(thread))
            return 0;
        navTrace(ndlError, s_litFailed);
    }
    if (m_xacdb)
        m_xacdb->unlock();
    CNdlJobQueue *queue = getJobQueue();
    m_xacdb = openXacdb(m_heap, queue);
    if (m_xacdb) {
        m_xacdb->setLoaded();
        navTrace(ndlTrace, s_xacdbOpened);
    } else {
        if (isStopping(thread))
            return 0;
        navTrace(ndlError, s_xacdbFailed);
    }
    m_state = STARTED;
    return 1;
}

void CNdlLoader::shutdown()
{
    int state = m_state;
    m_state = STOPPING;
    navTrace(ndlTrace, s_shuttingDown);
    int isLocked = 0;
    int isSaved = 0;
    if (((m_region != 0) & (state == STARTED)) != 0) {
        for (unsigned int i = 0; i < getListenerCount(); i++) {
            if (listeners[i])
                listeners[i]->stopped();
        }
        sleepMilliseconds(100);
        isLocked = stopHeap(0);
        isSaved = 1;
        m_region->m_value = m_value2;
        m_region->m_lit = m_lit;
        m_region->m_xacdb = m_xacdb;
        m_region->m_checksum = getChecksum();
        if (!m_heap)
            assertFailed(s_heapSet, s_file, 0, 720);
        if (m_heap)
            m_region->m_start = m_heap->save();
        m_region->m_magic = REGION_MAGIC;
    }
    navTrace(ndlTrace, s_shutDown);
    unsigned int count = 0;
    do {
        if (count % 10 == 0) {
            raisePriority(1024);
            navTrace(ndlTrace, s_waitForPower);
        }
        count++;
        sleepMilliseconds(100);
    } while (isPowerDown());
    if (((m_region != 0) & (state == STARTED)) != 0)
        m_region->m_magic = 0;
    if (isLocked)
        heapMutex.unlock();
    if (isSaved)
        initNdlTypes();
    m_state = state;
}

void CNdlLoader::initHeap()
{
    if (m_heap) {
        if (m_region && m_heap == (CNdlHeap *)m_region->m_heap)
            m_heap->~CNdlHeap();
        else
            delete m_heap;
        m_heap = 0;
    }
    CNdlRegion *region = 0;
    unsigned int size = 0;
    getSharedRegion(7, &region, &size);
    unsigned int minimum = heapOptions.m_heapSize;
    if (region && size >= minimum) {
        m_region = region;
        char *start = alignAddress(region->m_data, 8);
        size -= start - (char *)region;
        if (useSharedHeap(start, size))
            return;
        m_heap = new (m_region->m_heap) CNdlHeap(start, size, 10000, 1);
    } else {
        size = heapOptions.m_heapSize;
        m_heap = new CNdlHeap(size, 10000, 0);
    }
    if (!m_heap)
        stopLoader();
    if (!m_heap->isValid())
        stopLoader();
    initNdlTypes();
    initNdlFiles();
    navTrace(ndlTrace, s_heapReady, m_heap, size);
}

int CNdlLoader::useSharedHeap(char *start, unsigned int size)
{
    if (!isRegionValid() || !m_region) {
        navTrace(ndlTrace, s_normalStartup);
        return 0;
    }
    m_region->m_magic = 0;
    navTrace(ndlTrace, s_recovering);
    int difference = start - m_region->m_start;
    if (difference) {
        navTrace(ndlWarning, s_moved, difference);
        return 0;
    }
    m_value2 = m_region->m_value;
    m_lit = m_region->m_lit;
    m_xacdb = m_region->m_xacdb;
    m_heap = new (m_region->m_heap) CNdlHeap(start, size, 10000, 0);
    int isRecovered;
    if (m_heap && m_heap->isValid()) {
        int isValid = 1;
        isValid = isValid && m_heap->startRecovery(0);
        if (m_lit) {
            isValid = isValid && m_lit->recover(0);
            m_lit->setLoaded();
        }
        if (m_xacdb) {
            isValid = isValid && m_xacdb->recover(0);
            m_xacdb->setLoaded();
        }
        for (unsigned int i = 0; i < getListenerCount(); i++) {
            if (listeners[i])
                listeners[i]->started();
        }
        isValid = isValid && m_heap->finishRecovery();
        isRecovered = isValid;
    } else {
        isRecovered = 0;
    }
    if (isRecovered) {
        navTrace(ndlTrace, s_recovered);
    } else {
        navTrace(ndlError, s_recoveryFailed);
        if (m_heap)
            m_heap->~CNdlHeap();
        m_heap = 0;
        m_value2 = 0;
        m_lit = 0;
        m_xacdb = 0;
    }
    return isRecovered;
}
