/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-follow-jumps */
/* asmtree-syms: opendir=0x0804ba88 readdir=0x08049f4c closedir=0x0804cee0 strlen=0x0804cc08 strcmp=0x0804bcd4 _ZN9CNTMTrailC1Ev=0x0820ccf0 _ZN9CNTMTrailD1Ev=0x0820d5dc _ZN17CNTMTrailIteratorC1Ev=0x0820cb3e _ZN16CNTMTrailManagerC1Ev=0x0820c870 _ZN16CNTMTrailManagerD1Ev=0x0820cac4 */
#include "CNTMTrail.h"
#include "navTrace.h"

struct SDirectory;

struct SDirectoryEntry {
    int m_0[5];
    char m_name[1];
};

extern "C" {
SDirectory *opendir(const char *path);
SDirectoryEntry *readdir(SDirectory *directory);
int closedir(SDirectory *directory);
unsigned strlen(const char *text);
int strcmp(const char *left, const char *right);
}

extern CNTMTrail emptyTrail __asm__("d_09b0dc9c");
extern char trailInfoTrace[] __asm__("d_09b9e6cc");
extern char trailErrorTrace[] __asm__("d_09b9e6dc");
extern const char s_metaInfo[] __asm__("s_0941d9d0");
extern const char s_trailsFound[] __asm__("s_0941d9d8");
extern const char s_pathNotFound[] __asm__("s_0941da14");

void CNTMTrailManager::findFirst()
{
    unsigned short index;
    for (index = 0; index < eTrails; index++)
        if (m_trails[index].m_id)
            break;
    m_first.m_index = index;
}

bool CNTMTrailManager::registerTrail(unsigned id)
{
    bool registered = false;
    if (id && !isUsed(id)) {
        if (id <= eTrails) {
            m_trails[id - 1].m_id = id;
            findFirst();
            registered = true;
        }
    }
    return registered;
}

unsigned short CNTMTrailManager::createTrail()
{
    if (m_mutex.acquire() == 0) {
        unsigned short id;
        for (id = 1; id <= eTrails; id++)
            if (!m_trails[id - 1].m_id)
                break;
        if (!registerTrail(id))
            id = 0;
        if (m_mutex.release() != 0)
            id = 0;
        return id;
    }
    return 0;
}

static inline int isTrailNumber(int length, unsigned short number)
{
    return length == 8 && number;
}

CNTMTrailManager::CNTMTrailManager() : m_mutex(CNavMutex::unlocked())
{
    m_mutex.create();
    m_first.m_index = eTrails;
    m_end.m_index = eTrails;
    int count = 0;
    SDirectory *directory = opendir(trailPath());
    if (directory) {
        for (;;) {
            SDirectoryEntry *entry = readdir(directory);
            if (!entry)
                break;
            if (strlen(entry->m_name) == 12 && strcmp(&entry->m_name[8], s_metaInfo) == 0) {
                const char *end = entry->m_name;
                unsigned short number = 0;
                while (!(*end < '0' || *end > '9'))
                    number = number * 10 + *end++ - '0';
                if (isTrailNumber(end - entry->m_name, number)) {
                    registerTrail(number);
                    count++;
                }
            }
        }
        closedir(directory);
        navTrace(trailInfoTrace, s_trailsFound, count, trailPath());
    } else {
        navTrace(trailErrorTrace, s_pathNotFound, trailPath());
    }
}

bool CNTMTrailManager::removeTrail(unsigned id)
{
    if (m_mutex.acquire() == 0) {
        bool removed = false;
        if (id) {
            CNTMTrail &trail = m_trails[id - 1];
            if (trail.m_id) {
                removed = true;
                trail.remove();
                trail.m_id = 0;
                findFirst();
            }
        }
        if (m_mutex.release() != 0)
            removed = false;
        return removed;
    }
    return false;
}

CNTMTrailManager::~CNTMTrailManager()
{
    m_mutex.release();
    m_mutex.destroy();
}

void CNTMTrailIterator::next()
{
    while (m_index < CNTMTrailManager::eTrails) {
        ++m_index;
        if (m_index < CNTMTrailManager::eTrails && CNTMTrailManager::instance().m_trails[m_index].isValid())
            break;
    }
}

CNTMTrail &CNTMTrailIterator::trail() const
{
    for (; m_index < CNTMTrailManager::eTrails; ++const_cast<CNTMTrailIterator *>(this)->m_index)
        if (CNTMTrailManager::instance().m_trails[m_index].isValid())
            return CNTMTrailManager::instance().m_trails[m_index];
    return emptyTrail;
}
