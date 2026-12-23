/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CLwtCacheEntryC1Ev=0x08f06916 _ZN15CLwtCacheHeaderC1Ev=0x08f0698c _ZN13CLwtCacheInfoC1EP13CISLitColumnsj=0x08f06a24 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN22CLwtLocationInputCacheC1Ev=0x08f06a80 _ZTV22CLwtLocationInputCache=0x0991d8c4 _ZN20CLwtBlockCalculationC1EPKc=0x08f0e5d4 _ZN21CLwtLoadedBlockLockerC1EPKcii=0x08f0e8a4 _ZN15CLwtBlockLoaderC1EPKcii=0x08f0ea24 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _Znwj=0x0807e738 memcpy=0x08049910 memset=0x0804b7cc */
#include "CLwtLocationInputCache.h"
#include "lwtTracing.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

unsigned calcChecksum(unsigned start, const void *data, unsigned size) __asm__("FUN_08e83524");
int getSharedRegion(int id, SLwtSavedCache **region, unsigned *size) __asm__("FUN_08e82a30");
int readBlockRanges(CISLitSearchPool *pool, const CISLitColumns *columns, int maximum, CLwtCacheEntry *entries, int *isCanceled) __asm__("FUN_08ccd420");

struct SLwtConfig {
    int m_0[16];
    int m_cacheHeapSize;
};

extern const SLwtConfig lwtConfig __asm__("d_098749e8");

extern const char s_lockingLoaded[] __asm__("s_0991d8e0");
extern const char s_lockingFinished[] __asm__("s_0991d914");
extern const char s_start[] __asm__("s_0991d970");
extern const char s_enterState[] __asm__("s_0991d990");
extern const char s_cachingCanceled[] __asm__("s_0991d9a4");
extern const char s_cachingFinished[] __asm__("s_0991d9e0");
extern const char s_cancel[] __asm__("s_0991da2c");
extern const char s_recoverDone[] __asm__("s_0991da70");
extern const char s_recoverNotPossible[] __asm__("s_0991da98");
extern const char s_recoverNoMemory[] __asm__("s_0991dad8");
extern const char s_allocate[] __asm__("s_0991db20");
extern const char s_calcNeededBlocks[] __asm__("s_0991db6c");
extern const char s_lockLoadedFirst[] __asm__("s_0991db80");
extern const char s_loadFirst[] __asm__("s_0991db94");
extern const char s_lockLoadedOthers[] __asm__("s_0991dba0");
extern const char s_loadOthers[] __asm__("s_0991dbb4");
extern const char s_blockRange[] __asm__("s_0991eb44");
extern const char s_blockSum[] __asm__("s_0991eb6c");
extern const char s_processed[] __asm__("s_0991eb88");
extern const char s_storeFailed[] __asm__("s_0991eba8");
extern const char s_limitReached[] __asm__("s_0991ebcc");

CLwtCacheEntry::CLwtCacheEntry()
{
    m_firstBlock = 0;
    m_blockAmount = 0;
    m_lockedAmount = 0;
    m_priority = 0;
}

CLwtCacheHeader::CLwtCacheHeader()
{
    m_entryAmount = 0;
    m_isCalculated = 0;
    m_type = -1;
    m_country[0] = 0;
    m_state[0] = 0;
    m_town[0] = 0;
}

int CLwtBlockTable::getBlock(unsigned short index) const
{
    if (index < m_amount)
        return m_blocks[index].m_id;
    return -1;
}

void CLwtCacheInfo::reset()
{
    m_header.reset();
    m_usedSize = 0;
    for (unsigned i = 0; i < CLwtCacheHeader::EntryAmount; i++)
        m_header.m_entries[i].m_lockedAmount = 0;
    m_blocks.reset();
}

CLwtLocationInputCache::CLwtLocationInputCache()
    : m_directory(0), m_pool(0), m_saved(0), m_info(&m_columns, lwtConfig.m_cacheHeapSize - 0x100000), m_isReady(0), m_isRecovered(0),
      m_isFinished(0), m_state(StateAmount)
{
    m_info.reset();
}

void CLwtLocationInputCache::init(CISGdbLitMainDirectory *directory, CISLitSearchPool *pool)
{
    m_directory = directory;
    m_pool = pool;
    m_isReady = (m_isReady & (pool && directory)) != 0;
    if (m_isRecovered && m_info.m_header.isCalculated()) {
        lwtTrace(lwtTraceInfo, s_lockingLoaded);
        m_info.m_blocks.reset();
        m_states[1]->enter(&m_info, m_directory, m_pool);
        m_states[3]->enter(&m_info, m_directory, m_pool);
        lwtTrace(lwtTraceInfo, s_lockingFinished, m_info.m_usedSize, m_info.m_blocks.getAmount(), m_info.m_blocks.getCollisions());
    }
}

int CLwtLocationInputCache::start(int *isWorking)
{
    *isWorking = 0;
    if (m_isReady && m_state < StateAmount) {
        m_isCanceled = 0;
        lwtTrace(lwtTraceInfo, s_start);
        while (m_state < StateAmount && !m_isCanceled) {
            *isWorking = 1;
            lwtTrace(lwtTraceInfo, s_enterState, m_states[m_state]->getName());
            m_states[m_state]->enter(&m_info, m_directory, m_pool);
            if (m_isCanceled)
                lwtTrace(lwtTraceInfo, s_cachingCanceled);
            else
                m_state++;
        }
        if (!m_isCanceled && m_state == StateAmount) {
            m_isFinished = 1;
            lwtTrace(lwtTraceInfo, s_cachingFinished, m_info.m_usedSize, m_info.m_blocks.getAmount(), m_info.m_blocks.getCollisions());
        }
    }
    return 1;
}

void CLwtLocationInputCache::unlock()
{
    if (m_isReady) {
        CLwtBlockTable &blocks = m_info.m_blocks;
        for (int i = blocks.getAmount() - 1; i >= 0; i--) {
            int number = blocks.getBlock(i);
            if (number != -1 && blocks.has(number)) {
                CISGdbLitBlockPointer block = m_directory->getLitBlock(number, 0);
                if (block.m_object)
                    block.m_object->releaseSoftLock();
            }
        }
        blocks.reset();
        m_isFinished = 0;
    }
}

void CLwtLocationInputCache::cancel(int isRemoved)
{
    if (m_isReady) {
        m_isCanceled = 1;
        if (m_state < StateAmount) {
            m_states[m_state]->cancel();
            lwtTrace(lwtTraceInfo, s_cancel, isRemoved ? 'T' : 'F');
        }
    }
}

void CLwtLocationInputCache::recover()
{
    if (m_saved) {
        int isMagic = m_saved->m_magic == 0xdadababa;
        int isChecked = calcChecksum(0, &m_saved->m_header, sizeof(m_saved->m_header)) == m_saved->m_checksum;
        if (isMagic) {
            if (isChecked) {
                memcpy(&m_info.m_header, &m_saved->m_header, sizeof(m_info.m_header));
                m_isReady = 1;
                m_isRecovered = 1;
                lwtTrace(lwtTraceInfo, s_recoverDone);
                return;
            }
        }
        lwtTrace(lwtTraceInfo, s_recoverNotPossible, isMagic ? 'T' : 'F', isChecked ? 'T' : 'F');
    } else {
        lwtTrace(lwtTraceInfo, s_recoverNoMemory);
    }
}

void CLwtLocationInputCache::save()
{
    if (m_saved) {
        m_saved->m_magic = 0xdadababa;
        CLwtCacheHeader *header = &m_saved->m_header;
        memcpy(header, &m_info.m_header, sizeof(*header));
        m_saved->m_checksum = calcChecksum(0, header, sizeof(*header));
    }
}

void CLwtLocationInputCache::allocateCacheInfo()
{
    SLwtSavedCache *region = 0;
    unsigned size = 0;
    getSharedRegion(14, &region, &size);
    if (region && size >= sizeof(SLwtSavedCache))
        m_saved = region;
    m_isReady = 1;
    lwtTrace(lwtTraceInfo, s_allocate, lwtConfig.m_cacheHeapSize, m_info.m_limit);
}

void CLwtLocationInputCache::createStates()
{
    m_states[0] = new CLwtBlockCalculation(s_calcNeededBlocks);
    m_states[1] = new CLwtLoadedBlockLocker(s_lockLoadedFirst, 0, 4);
    m_states[2] = new CLwtBlockLoader(s_loadFirst, 0, 4);
    m_states[3] = new CLwtLoadedBlockLocker(s_lockLoadedOthers, 5, 255);
    m_states[4] = new CLwtBlockLoader(s_loadOthers, 5, 255);
    m_isReady = m_states[0] != 0;
    for (unsigned short i = 1; i < StateAmount; i++)
        m_isReady = m_states[i] ? m_isReady & 1 : 0;
}

unsigned short CLwtBlockTable::getHash(int block) const
{
    return block % HashAmount;
}

int CLwtBlockTable::has(int block) const
{
    short i = m_hashes[getHash(block)];
    int result = 0;
    for (; i != -1; i = m_blocks[i].m_next) {
        if (m_blocks[i].m_id == block) {
            result = m_blocks[i].m_flags & 1;
            break;
        }
    }
    return result;
}

void CLwtBlockCalculation::enter(CLwtCacheInfo *info, CISGdbLitMainDirectory *directory, CISLitSearchPool *pool)
{
    info->m_header.m_entryAmount = 0;
    memset(info->m_header.m_entries, 0, sizeof(info->m_header.m_entries));
    int amount = readBlockRanges(pool, info->m_columns, CLwtCacheHeader::EntryAmount, info->m_header.m_entries, &m_isCanceled);
    if ((!m_isCanceled && amount >= 0) != 0) {
        info->m_header.m_entryAmount = amount;
        info->m_header.m_isCalculated = 1;
        int sum = 0;
        for (int i = 0; i < amount; i++) {
            sum += info->m_header.m_entries[i].m_blockAmount;
            lwtTrace(lwtTraceInfo, s_blockRange, info->m_header.m_entries[i].m_firstBlock, info->m_header.m_entries[i].m_blockAmount,
                     info->m_header.m_entries[i].m_priority);
        }
        lwtTrace(lwtTraceInfo, s_blockSum, sum);
    }
}

void CLwtBlockState::enter(CLwtCacheInfo *info, CISGdbLitMainDirectory *directory, CISLitSearchPool *pool)
{
    m_entry = 0;
    m_block = 0;
    m_directory = directory;
    int amount = 0;
    CLwtCacheEntry *entry = info->m_header.m_entries;
    for (; m_entry < info->m_header.m_entryAmount && !m_isCanceled && info->m_usedSize < info->m_limit; m_entry++, entry++) {
        if (entry->getPriority() >= m_firstPriority && entry->getPriority() <= m_lastPriority)
            amount += lock(entry, &info->m_blocks, &info->m_usedSize, info->m_limit);
    }
    lwtTrace(lwtTraceInfo, s_processed, amount, info->m_usedSize, info->m_limit);
}

int CLwtLoadedBlockLocker::lock(CLwtCacheEntry *entry, CLwtBlockTable *table, unsigned *size, unsigned limit)
{
    int result = 0;
    int amount = entry->m_blockAmount;
    int number = entry->m_firstBlock + m_block;
    for (; m_block < amount && !m_isCanceled; m_block++, number++) {
        CISGdbLitBlockPointer block = m_directory->getLitBlock(number, 0);
        if (block.m_object) {
            *size += block.m_object->getSize();
            if (!table->has(number)) {
                block.m_object->addSoftLock();
                entry->m_lockedAmount++;
                result++;
                if (!table->add(number)) {
                    lwtTrace(lwtTraceInfo, s_storeFailed, number);
                    break;
                }
            }
            if (*size > limit) {
                lwtTrace(lwtTraceInfo, s_limitReached, m_entry, m_block);
                break;
            }
        }
    }
    if (!m_isCanceled)
        m_block = 0;
    return result;
}

int CLwtBlockLoader::lock(CLwtCacheEntry *entry, CLwtBlockTable *table, unsigned *size, unsigned limit)
{
    int result = 0;
    int amount = entry->m_blockAmount;
    for (; m_block < amount && !m_isCanceled; m_block++) {
        int number = entry->m_firstBlock + m_block;
        CISGdbLitBlockPointer block = m_directory->getLitBlock(number, 0);
        if (!block.m_object) {
            block = m_directory->getLitBlock(entry->m_firstBlock + m_block, 1);
            if (block.m_object) {
                *size += block.m_object->getSize();
                block.m_object->addSoftLock();
                if (!table->add(number)) {
                    lwtTrace(lwtTraceInfo, s_storeFailed, number);
                    break;
                }
                entry->m_lockedAmount++;
                result++;
                if (*size > limit) {
                    lwtTrace(lwtTraceInfo, s_limitReached, m_entry, m_block);
                    break;
                }
            }
        }
    }
    if (!m_isCanceled)
        m_block = 0;
    return result;
}
