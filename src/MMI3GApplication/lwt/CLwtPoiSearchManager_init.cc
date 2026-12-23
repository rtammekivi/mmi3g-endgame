/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CLwtTextSourceC1EPv=0x08f2a158 _ZN12CISLitParserD1Ev=0x0822c41c _ZN19CLwtPoiTypeSearcherC1EPvP16CISLitSearchPoolP14CLwtTextSource=0x08f27b00 _ZN18CLwtPoiResultEntryC1Ev=0x08f1fddc _ZN24CLwtPoiAttributeSearcherC1EPvP16CISLitSearchPoolP14CLwtTextSource=0x08f27ce8 _ZN24CLwtPoiAttributeSearcherD1Ev=0x08f27d20 _ZN17CLwtPoiResultListC1EP18CLwtPoiResultEntryPS1_tt=0x08f2b7b4 _ZN17CLwtPoiResultListD1Ev=0x08f2b7e0 memcpy=0x08049910 _ZN23CLwtPoiRouteGeoSearcherC1EP16CISLitSearchPoolP14CLwtTextSourceP9CRouteWayRK14SLwtPoiRequest=0x08f268bc _ZN23CLwtPoiRouteGeoSearcherD1Ev=0x08f26910 _ZN20CLwtPoiRouteSearcherC1EP16CISLitSearchPoolP14CLwtTextSourceP9CRouteWayRK14SLwtPoiRequest=0x08f26b9c _ZN20CLwtPoiRouteSearcherD1Ev=0x08f26bd8 */
#pragma interface

#include "CLwtLitAccess.h"
#include "CLwtPoiSearchManager.h"
#include "lwtText.h"
#include "lwtTracing.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

class CISLitParser {
public:
    ~CISLitParser();
};

class CLwtTextSource {
public:
    CLwtTextSource(void *source);
    ~CLwtTextSource() {}

private:
    void *m_source;
    CISLitParser m_parser;
    int m_values[660];
};

class CLwtPoiAttributeSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiAttributeSearcher(void *source, CISLitSearchPool *pool, CLwtTextSource *texts);
    ~CLwtPoiAttributeSearcher();
    int open(int number) __asm__("FUN_08f1c6b4");
    void setPosition(int number, int x, int y, int width, int country) __asm__("FUN_08f27d7c");
    int getType() const __asm__("FUN_08f1c6a0");

private:
    int m_values[23];
};

class CLwtPoiRouteGeoSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiRouteGeoSearcher(CISLitSearchPool *pool, CLwtTextSource *texts, CRouteWay *way, const SLwtPoiRequest &request);
    ~CLwtPoiRouteGeoSearcher();
    CISLitColumns *getColumns() __asm__("FUN_08f1c70c");

private:
    int m_values[1331];
};

class CLwtPoiRouteSearcher : public CLwtPoiSearcher {
public:
    CLwtPoiRouteSearcher(CISLitSearchPool *pool, CLwtTextSource *texts, CRouteWay *way, const SLwtPoiRequest &request);
    ~CLwtPoiRouteSearcher();
    void setNumber(int number) __asm__("FUN_08f1c6f8");

private:
    int m_values[1328];
};

int openLitColumns(CISLitSearchPool *pool, int first, unsigned long long *types, int mode) __asm__("FUN_08cccd70");

extern const char poisAllocated[] __asm__("s_09920f54");
extern const char noPoiMemory[] __asm__("s_09920f8c");
extern const char routeRefiltered[] __asm__("s_09921148");
extern const char routeGeoSearchStarted[] __asm__("s_0992118c");
extern const char routeSearchStarted[] __asm__("s_099211e4");
extern const char noRoute[] __asm__("s_0992123c");

enum { TypePosition = 20, TextSize = 120, SchemaCategory = 5000, TypeAmount = 2 };

static inline int isEqual(int first, int second)
{
    return first == second;
}

int CLwtPoiSearchManager::init()
{
    CLwtLitAccess *access = getLwtLitAccess();
    m_source = access->getSource();
    m_pool = access->getPool();
    m_iterator = access->getIterator();
    m_texts = new CLwtTextSource(m_source);
    m_typeSearcher = new CLwtPoiTypeSearcher(m_source, m_pool, m_texts);
    m_search.setIterator(m_iterator);
    m_list.setIterator(m_iterator);
    return 1;
}

void CLwtPoiSearchManager::allocate(unsigned amount)
{
    unsigned capacity = m_list.allocate(amount);
    if (capacity) {
        unsigned long long types = 0;
        m_hasPositions = openLitColumns(m_pool, 2, &types, 0) > 1 || (int)types;
        lwtTrace(lwtTraceInfo, poisAllocated, capacity);
    } else {
        lwtTrace(lwtTraceInfo, noPoiMemory);
    }
}

void CLwtPoiSearchManager::release()
{
    delete m_typeSearcher;
    m_typeSearcher = 0;
    m_source = 0;
    m_pool = 0;
    if (m_texts) {
        delete m_texts;
        m_texts = 0;
    }
    m_iterator = 0;
}

void CLwtPoiSearchManager::startRouteSearch(const SLwtPoiRequest &request)
{
    CRouteWay way;
    int number = openRoute(&way);
    if (number) {
        int isSame = m_request.isEqual(request);
        unsigned change = CLwtPoiSearch::Different;
        if (isSame)
            change = m_search.compare(request);
        bool isNew = false;
        if (!isSame || number != m_route)
            isNew = true;
        if (isNew || change) {
            int filterAmount = m_search.getFilterAmount(request);
            if (isEqual(isNew, 0) & isEqual(change, CLwtPoiSearch::FilterChanged)) {
                isNew |= m_list.isFull();
                m_search.refilter(0, isNew ^ 1);
                lwtTrace(lwtTraceInfo, routeRefiltered, isNew ? 'T' : 'F');
            }
            if (isNew || change != CLwtPoiSearch::FilterChanged) {
                int state;
                getLwtPoiResultHandlers()->add(request, 1);
                m_search.setMode(filterAmount ? 2 : 0);
                int width = request.m_width;
                int length = request.m_length;
                int maximum = request.m_maximum;
                if (request.m_hasPosition) {
                    lwtTrace(lwtTraceInfo, routeGeoSearchStarted, request.getX(), request.getY(), width, length, maximum);
                    CLwtPoiRouteGeoSearcher searcher(m_pool, m_texts, &way, request);
                    request.copyColumns(searcher.getColumns());
                    state = m_search.run(&searcher, 1, 1);
                } else {
                    lwtTrace(lwtTraceInfo, routeSearchStarted, request.getX(), request.getY(), width, length, maximum);
                    CLwtPoiRouteSearcher searcher(m_pool, m_texts, &way, request);
                    searcher.setNumber(request.getTypeX());
                    state = m_search.run(&searcher, 1, 1);
                }
                if (!state) {
                    m_route = number;
                    memcpy(&m_request, &request, sizeof m_request);
                } else {
                    m_request.finish();
                }
            } else {
                getLwtPoiResultHandlers()->finish(request, &m_list);
            }
        } else {
            getLwtPoiResultHandlers()->finish(request, &m_list);
        }
    } else {
        lwtTrace(lwtTraceInfo, noRoute);
        m_request.finish();
        failLwtPoiRequest(request);
    }
}
