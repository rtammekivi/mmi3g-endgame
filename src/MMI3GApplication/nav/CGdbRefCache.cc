/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN12CGdbRefCacheC1Ei=0x08cad804 _Znaj=0x0807e760 memcpy=0x08049910 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbLineRefUpdates.h"
#include "gdbCheck.h"

struct SGdbRefCacheItem {
    int m_twid;
    int m_isUsed;
    int m_wasUsed;
    short m_count;
    CGdbLineRef m_references[2];
};

class CGdbRefCache {
public:
    CGdbRefCache(int size);
    void startNew() __asm__("FUN_08cad8f0");
    int findTwid(int twid) __asm__("FUN_08cad980");
    int findInsertPos() __asm__("FUN_08cada90");
    int addItem(int twid, CGdbLineRef *references, int count) __asm__("FUN_08cadbb8");
    int getItem(int twid, CGdbLineRef *references) __asm__("FUN_08cadcb0");

private:
    int isMissing(const CGdbLineRef *references) const { return !m_cache | !references; }

    int m_size;
    int m_usedCacheSize;
    SGdbRefCacheItem *m_cache;
    int m_overwritePos;
    int m_searchPos;
};

extern const CGTraceInfo createInfo __asm__("d_0981dc34");
extern const CGTraceInfo startInfo __asm__("d_0981dc40");
extern const CGTraceInfo findInfo __asm__("d_0981dc4c");
extern const CGTraceInfo insertInfo __asm__("d_0981dc58");
extern const char noMemoryText[] __asm__("s_0981da4c");
extern const char cacheCondition[] __asm__("s_0981da70");
extern const char noCacheText[] __asm__("s_0981da9c");
extern const char searchCondition[] __asm__("s_0981dae8");
extern const char searchText[] __asm__("s_0981db08");
extern const char writeCondition[] __asm__("s_0981db58");
extern const char writeText[] __asm__("s_0981db7c");
extern const char noWriteCacheText[] __asm__("s_0981dba0");

void *operator new[](unsigned size) throw();

CGdbRefCache::CGdbRefCache(int size)
{
    CGTraceScope scope(&createInfo);
    m_cache = new SGdbRefCacheItem[size];
    if (!m_cache)
        CGCHECK(2, &createInfo, 24, cacheCondition, (noMemoryText));
    if (m_cache)
        m_size = size;
    else
        m_size = 0;
    m_usedCacheSize = 0;
    m_overwritePos = 0;
    m_searchPos = 0;
}

void CGdbRefCache::startNew()
{
    CGTraceScope scope(&startInfo);
    if (!m_cache) {
        CGCHECK(2, &startInfo, 54, cacheCondition, (noCacheText));
        return;
    }
    for (int i = 0; i < m_usedCacheSize; i++) {
        m_cache[i].m_wasUsed = m_cache[i].m_isUsed;
        m_cache[i].m_isUsed = 0;
    }
}

int CGdbRefCache::findTwid(int twid)
{
    CGTraceScope scope(&findInfo);
    if (m_searchPos >= m_usedCacheSize) {
        if (m_searchPos > m_usedCacheSize)
            CGCHECK(2, &findInfo, 73, searchCondition, (searchText));
        m_searchPos = 0;
    }
    if (!m_cache) {
        CGCHECK(2, &findInfo, 79, cacheCondition, (noCacheText));
        return -1;
    }
    int i;
    for (i = m_searchPos; i < m_usedCacheSize; i++) {
        if (m_cache[i].m_twid == twid) {
            m_searchPos = i;
            return i;
        }
    }
    for (i = 0; i < m_searchPos; i++) {
        if (m_cache[i].m_twid == twid) {
            m_searchPos = i;
            return i;
        }
    }
    return -1;
}

int CGdbRefCache::findInsertPos()
{
    CGTraceScope scope(&insertInfo);
    if (m_usedCacheSize < m_size)
        return m_usedCacheSize++;
    if (m_overwritePos >= m_usedCacheSize) {
        CGCHECK(2, &insertInfo, 125, writeCondition, (writeText));
        m_overwritePos = 0;
    }
    if (!m_cache) {
        CGCHECK(2, &insertInfo, 131, cacheCondition, (noWriteCacheText));
        return -1;
    }
    int i;
    for (i = m_overwritePos; i < m_usedCacheSize; i++) {
        if (!m_cache[i].m_isUsed && !m_cache[i].m_wasUsed) {
            m_overwritePos = i;
            return i;
        }
    }
    for (i = 0; i < m_overwritePos; i++) {
        if (!m_cache[i].m_isUsed && !m_cache[i].m_wasUsed) {
            m_overwritePos = i;
            return i;
        }
    }
    return -1;
}

int CGdbRefCache::getItem(int twid, CGdbLineRef *references)
{
    int position = findTwid(twid);
    if (position < 0 || isMissing(references))
        return 0;
    SGdbRefCacheItem &item = m_cache[position];
    item.m_isUsed = 1;
    for (int i = 0; i < item.m_count; i++)
        references[i] = item.m_references[i];
    return item.m_count;
}
