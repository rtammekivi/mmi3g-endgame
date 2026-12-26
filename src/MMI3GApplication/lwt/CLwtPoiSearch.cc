/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtPoiSearchC1EP17CLwtPoiResultListt=0x08f2c95c _ZTV13CLwtPoiSearch=0x099232cc _ZN19CLwtPoiSearchTargetC2Ev=0x08f2c3e0 _ZN17CLwtPoiPendingSetC1Ejj=0x08f2c824 _ZN26CLwtPoiSearchFilterManagerC1Ev=0x08f2d060 _ZN14CLwtPoiPendingC1ERK18CLwtPoiResultEntry=0x08f2c554 _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc _ZN19CLwtPoiResultHandleC1EP17CLwtPoiResultListNS_5StateEit=0x08f1c1b4 _ZN19CLwtPoiResultHandleC1ENS_5StateE=0x08f1c19a */
#include "CISLitDatabaseIterator.h"
#include "CLwtPoiResultHandlers.h"
#include "CLwtPoiSearch.h"
#include "lwtTracing.h"

struct SSearchPause {
    int m_0[7];
    int m_time;
};

struct SSearchPauseStep {
    int m_0[8];
    int m_distance;
};

int navSleep(unsigned short time) __asm__("FUN_08e880d8");

extern const char refilterText[] __asm__("s_0992332c");
extern const SSearchPause searchPause __asm__("d_098749e8");
extern const SSearchPauseStep searchPauseStep __asm__("d_09874a28");

CLwtPoiSearch::CLwtPoiSearch(CLwtPoiResultList *list, unsigned short capacity)
    : m_list(list)
    , m_pending(capacity, CLwtPoiPendingSet::BucketAmount)
    , m_iterator(0)
    , m_searcher(0)
    , m_mode(0)
    , m_reserved(0)
    , m_pendingAmount(0)
    , m_capacity(capacity)
    , m_distance(0)
    , m_isSorted(0)
    , m_hasNewFilter(0)
    , m_isStopped(0)
{
}

void CLwtPoiSearch::reset()
{
    m_mode = 0;
    m_reserved = 0;
    m_pendingAmount = 0;
}

void CLwtPoiSearch::stop()
{
    if (m_searcher && !m_isStopped) {
        m_searcher->cancel();
        m_isStopped = 1;
    }
}

void CLwtPoiSearch::refilter(int maximum, int isSorted)
{
    unsigned before = m_list->getAmount();
    m_filters.attach(m_iterator);
    CLwtPoiResultEntry *entry = m_list->getEntries();
    for (unsigned short i = 0; i < m_list->getAmount(); i++, entry++) {
        entry->m_source = m_iterator;
        entry->m_isSelected = m_filters.isMatching(*entry, 1);
    }
    setLitAttributes(m_iterator, 0, 0);
    if (maximum)
        m_list->keepSelected(maximum);
    else
        m_list->keepSelectedOnly(isSorted);
    lwtTrace(lwtTraceInfo, refilterText, before, m_list->getAmount());
}

void CLwtPoiSearch::updateFilter(const SLwtPoiRequest &request)
{
    m_filters.compare(request);
    m_filters.buildFilters(request);
    m_hasNewFilter = 1;
}

int CLwtPoiSearch::isComplete(unsigned distance)
{
    int isComplete = 0;
    if (m_list->isFull() && distance >= m_list->getLastIndex())
        isComplete = 1;
    return isComplete;
}

void CLwtPoiSearch::loadPending()
{
    m_pending.sort();
    for (unsigned short i = 0; i < m_pending.getAmount(); i++) {
        const CLwtPoiPending &pending = m_pending.getValue(i);
        if (m_iterator->position(&pending.m_location, 0, 0)) {
            const char *name = m_iterator->getDisplayText();
            if (name) {
                CLwtPoiResultEntry entry;
                entry.set(pending.m_position, pending.m_location, name, m_iterator->getFirstTile(), m_iterator->getLastTile(), pending.m_index,
                          pending.m_language);
                entry.m_source = m_iterator;
                entry.m_hasDetails = ((unsigned)m_iterator->m_tileStart.m_block >> 31) ^ 1;
                if (m_filters.isMatching(entry, 0)) {
                    entry.setDetails(m_iterator->getName());
                    m_list->add(entry, m_isSorted ^ 1);
                }
            }
        }
    }
    m_pending.clear();
}

int CLwtPoiSearch::setDistance(int distance)
{
    int amount = 0;
    int step = distance - m_distance;
    if (searchPauseStep.m_distance > 0 && step >= searchPauseStep.m_distance) {
        navSleep(searchPause.m_time);
        m_distance = distance;
    }
    do {
        if (m_hasNewFilter) {
            refilter(distance, 0);
            m_hasNewFilter = 0;
        }
        switch (m_mode) {
        case ModeDirect:
        case ModeFiltered:
            amount = m_list->finish(distance, m_isSorted);
            getLwtPoiResultHandlers()->notify(CLwtPoiResultHandle(m_list, CLwtPoiResultHandle::StateSearching, distance, amount));
            break;
        case ModePending:
            loadPending();
            amount = m_list->finish(distance, m_isSorted);
            if (!m_hasNewFilter)
                getLwtPoiResultHandlers()->notify(CLwtPoiResultHandle(m_list, CLwtPoiResultHandle::StateSearching, distance, amount));
            break;
        }
    } while (m_hasNewFilter == 1);
    return amount;
}

int CLwtPoiSearch::addEntry(const CLwtPoiResultEntry &entry)
{
    switch (m_mode) {
    case ModeDirect:
        m_list->add(entry, m_isSorted ^ 1);
        break;
    case ModeFiltered:
        if (m_filters.isMatching(entry, 0))
            m_list->add(entry, m_isSorted ^ 1);
        break;
    case ModePending:
        if (m_pending.getAmount() >= m_capacity)
            loadPending();
        else
            m_pending.add(CLwtPoiPending(entry));
        break;
    case ModeCollecting:
        m_pending.add(CLwtPoiPending(entry));
        break;
    }
    return 1;
}

int CLwtPoiSearch::run(CLwtPoiSearcherBase *searcher, int isNew, int isNotifying)
{
    int result;
    m_searcher = searcher;
    m_isStopped = 0;
    m_isSorted = searcher->isSorted();
    m_hasNewFilter = 0;
    m_distance = 0;
    m_filters.attach(m_iterator);
    if (isNew)
        m_list->clear();
    m_pending.clear();
    if (m_searcher->search(this) && !m_isStopped) {
        if (m_mode == ModePending || m_mode == ModeCollecting)
            loadPending();
        m_list->load(m_isSorted);
        getLwtPoiResultHandlers()->notify(CLwtPoiResultHandle(m_list, CLwtPoiResultHandle::StateFinished, m_searcher->getDistance(), m_list->getAmount()));
        result = 0;
    } else {
        if (isNotifying || m_isStopped)
            getLwtPoiResultHandlers()->notify(CLwtPoiResultHandle(m_isStopped ? CLwtPoiResultHandle::StateCancelled : CLwtPoiResultHandle::StateFailed));
        result = m_isStopped ? Finished : Failed;
    }
    setLitAttributes(m_iterator, 0, 0);
    m_searcher = 0;
    return result;
}
