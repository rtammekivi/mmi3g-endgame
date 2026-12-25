/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14SLwtPoiRequestC1Ev=0x08f1e0b4 memcpy=0x08049910 _ZN18CLwtPoiGeoSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f27ee8 _ZN18CLwtPoiGeoSearcherD1Ev=0x08f27f44 _ZN19CLwtPoiAreaSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f281a8 _ZN19CLwtPoiAreaSearcherD1Ev=0x08f281e8 */
#pragma interface

#include "CLwtPoiDetailSearch.h"
#include "CLwtPoiSearchManager.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
}

struct SWayPosition {
    int m_x;
    int m_y;
};

struct SWayEnds {
    SWayPosition m_start;
    int m_8[2];
    SWayPosition m_end;
    int m_24[11];
};

int readWayEnds(unsigned way, int isReverse, SWayEnds *ends) __asm__("FUN_082731a4");
int getPointDistance(const SWayPosition *first, const SWayPosition *second) __asm__("FUN_0827c6ac");
void *peekQueue(CNavDataQueue *queue, unsigned *size) __asm__("FUN_081fb9b8");
int copyQueue(CNavDataQueue *queue, void *target, unsigned size, unsigned *copied) __asm__("FUN_081fbae8");
int isLwtRouteAvailable(int access) __asm__("FUN_08f1c688");

extern const char space[] __asm__("s_09921004");
extern const char notText[] __asm__("s_09921008");
extern const char handlerAdded[] __asm__("s_09921010");
extern const char filterUpdated[] __asm__("s_0992104c");
extern const char differentText[] __asm__("s_09921080");
extern const char widenedText[] __asm__("s_0992108c");
extern const char searchStopped[] __asm__("s_09921094");
extern const char noTypes[] __asm__("s_099210d0");
extern const char noTypeSearcher[] __asm__("s_0992110c");
extern const char positionSearchStarted[] __asm__("s_099213c4");
extern const char positionSearchFinished[] __asm__("s_09921408");
extern const char childGeoSearchStarted[] __asm__("s_09921448");
extern const char childAreaSearchStarted[] __asm__("s_0992149c");

extern const CLwtPoiSearchManager::SHandler searchHandler __asm__("d_09920fcc");
extern const CLwtPoiSearchManager::SHandler typeHandler __asm__("d_09920fd4");
extern const CLwtPoiSearchManager::SHandler routeHandler __asm__("d_09920fdc");
extern const CLwtPoiSearchManager::SHandler childHandler __asm__("d_09920fe4");
extern const CLwtPoiSearchManager::SHandler detailHandler __asm__("d_09920fec");
extern const CLwtPoiSearchManager::SHandler nameHandler __asm__("d_09920ff4");
extern const CLwtPoiSearchManager::SHandler positionHandler __asm__("d_09920ffc");

CLwtPoiSearchManager::Handler CLwtPoiSearchManager::getHandler(const SLwtPoiMessage *message, SLwtPoiRequest &request)
{
    Handler handler = 0;
    if (message->m_kind == SLwtPoiRequest::SearchCategory) {
        switch (message->m_command) {
        case 0:
            handler = searchHandler.m_handler;
            break;
        case 1:
            handler = typeHandler.m_handler;
            break;
        case 2:
            handler = routeHandler.m_handler;
            break;
        case 3:
            handler = childHandler.m_handler;
            break;
        case 4:
            handler = detailHandler.m_handler;
            break;
        }
        if (handler)
            request.setCategory(message);
    } else {
        m_message = message;
        switch (message->m_command) {
        case 5:
            handler = routeHandler.m_handler;
            break;
        case 6:
            handler = nameHandler.m_handler;
            break;
        case 7:
            handler = childHandler.m_handler;
            break;
        case 8:
            handler = positionHandler.m_handler;
            break;
        }
        if (handler)
            request.setNames(message);
    }
    return handler;
}

int CLwtPoiSearchManager::checkRequest(CNavDataQueue *queue)
{
    int isAdded = 0;
    unsigned size;
    SLwtPoiCommand command;
    if (!copyQueue(queue, &command, sizeof command, &size) && command.m_kind - 1 <= 1) {
        SLwtPoiRequest request;
        unsigned number;
        if (command.m_kind == SLwtPoiRequest::SearchCategory) {
            const SLwtPoiMessage *message = (const SLwtPoiMessage *)peekQueue(queue, &size);
            number = message->m_command;
            request.setCategory(message);
        } else {
            const SLwtPoiMessage *message = (const SLwtPoiMessage *)peekQueue(queue, &size);
            number = message->m_command;
            request.setNames(message);
        }
        if (m_request.isEqual(request)) {
            switch (number) {
            case 2:
            case 3:
            case 5:
            case 7: {
                unsigned change = m_search.compare(request);
                switch (change) {
                case CLwtPoiSearch::Unchanged:
                    isAdded = getLwtPoiResultHandlers()->add(request, 0);
                    lwtTrace(lwtTraceInfo, handlerAdded, isAdded ? space : notText);
                    break;
                case CLwtPoiSearch::FilterChanged:
                    m_search.updateFilter(request);
                    lwtTrace(lwtTraceInfo, filterUpdated, isAdded ? space : notText);
                    isAdded = getLwtPoiResultHandlers()->add(request, 1);
                    lwtTrace(lwtTraceInfo, handlerAdded, isAdded ? space : notText);
                    memcpy(&m_request, &request, sizeof m_request);
                    break;
                case CLwtPoiSearch::Widened:
                case CLwtPoiSearch::Different:
                    m_search.stop();
                    isAdded = 0;
                    lwtTrace(lwtTraceInfo, searchStopped, change == CLwtPoiSearch::Different ? differentText : widenedText);
                    memcpy(&m_request, &request, sizeof m_request);
                    break;
                }
                break;
            }
            case 4:
            case 6:
                isAdded = getLwtPoiResultHandlers()->add(request, 0);
                lwtTrace(lwtTraceInfo, handlerAdded, isAdded ? space : notText);
                break;
            }
        } else {
            m_search.stop();
        }
    }
    return isAdded;
}

void CLwtPoiSearchManager::getTypes(const SLwtPoiRequest &request)
{
    if (m_typeSearcher) {
        if (!m_request.isEqual(request) || m_request.isOtherCountry(request) || m_request.getTypeNumber() != request.getTypeNumber()) {
            int isCategory = request.getCategoryKind() == 1;
            int isWide = (unsigned)request.getFlags() >> 1 & 1;
            int type = request.getCategoryType();
            int number = request.getTypeX();
            int width = request.m_width;
            int country = request.m_country;
            m_typeSearcher->prepare(type, number, request.getX(), request.getY(), width, country, isCategory, isWide);
            m_typeSearcher->setNumber(request.getTypeNumber());
            m_search.reset();
            getLwtPoiResultHandlers()->add(request, 1);
            memcpy(&m_request, &request, sizeof m_request);
            switch (m_search.run(m_typeSearcher, 1, 1)) {
            case CLwtPoiSearch::Failed:
                lwtTrace(lwtTraceInfo, noTypes, request.getCategoryType(), request.getTypeX());
            case CLwtPoiSearch::Finished:
                m_request.finish();
                break;
            }
        } else {
            getLwtPoiResultHandlers()->finish(request, &m_list);
        }
    } else {
        lwtTrace(lwtTraceInfo, noTypeSearcher);
        m_request.finish();
        failLwtPoiRequest(request);
    }
}

int CLwtPoiSearchManager::openRoute(CRouteWay *way)
{
    int number = 0;
    way->openCurrent();
    if (!way->check() && isLwtRouteAvailable(m_routeAccess))
        number = way->getNumber();
    return number;
}

int CLwtPoiSearchManager::findRoutePosition(CRouteWay *way, int distance, int *x, int *y)
{
    int length = 0;
    int isFound = 0;
    unsigned link = way->getLink();
    while (link) {
        SWayEnds ends;
        if (readWayEnds(link & ~0x8001u, link & 1, &ends))
            break;
        length += getPointDistance(&ends.m_start, &ends.m_end);
        if (length > distance) {
            isFound = 1;
            *x = ends.m_end.m_x;
            *y = ends.m_end.m_y;
            m_route = way->getNumber();
            break;
        }
        link = way->moveToNextLink();
    }
    return isFound;
}

void CLwtPoiSearchManager::startNameSearch(const SLwtPoiRequest &request)
{
    if (!m_request.isEqual(request)) {
        CLwtPoiAreaSearcher searcher(m_source, m_pool, m_texts);
        int width;
        if (request.m_width)
            width = request.m_width;
        else
            width = DefaultWidth;
        int type = request.getTypeX();
        int number = request.getTypeY();
        CLwtPoiSearch *search = &m_search;
        searcher.setPosition(type, number, request.getX(), request.getY(), width, request.getFlags() & 1);
        search->getFilterAmount(request);
        search->setMode(1);
        getLwtPoiResultHandlers()->add(request, 1);
        memcpy(&m_request, &request, sizeof m_request);
        m_search.run(&searcher, 1, 1);
    } else {
        getLwtPoiResultHandlers()->finish(request, &m_list);
    }
}

void CLwtPoiSearchManager::getPositionDetails(const SLwtPoiRequest &request)
{
    if (!m_request.isEqual(request)) {
        int filterAmount = m_search.getFilterAmount(request);
        m_search.setMode(filterAmount ? 2 : 0);
        lwtTrace(lwtTraceInfo, positionSearchStarted, filterAmount);
        CLwtPoiGeoSearcher searcher(m_source, m_pool, m_texts);
        int width = request.m_width;
        searcher.setPosition(request.getX(), request.getY(), width);
        request.copyColumns(searcher.getColumns());
        getLwtPoiResultHandlers()->add(request, 1);
        memcpy(&m_request, &request, sizeof m_request);
        if (m_search.run(&searcher, 1, 1))
            lwtTrace(lwtTraceInfo, positionSearchFinished, m_list.getAmount());
    } else {
        getLwtPoiResultHandlers()->finish(request, &m_list);
    }
}

void CLwtPoiSearchManager::handleChildRequest(const SLwtPoiRequest &request)
{
    CLwtPoiDetailSearch *cache = getLwtPoiDetailSearch();
    if (cache) {
        if (!m_request.isEqual(request)) {
            int filterAmount = m_search.getFilterAmount(request);
            if (request.m_hasPosition) {
                lwtTrace(lwtTraceInfo, childGeoSearchStarted, filterAmount);
                CLwtPoiGeoSearcher searcher(m_source, m_pool, m_texts);
                int width = request.m_width;
                searcher.setPosition(request.getX(), request.getY(), width);
                request.copyColumns(searcher.getColumns());
                m_search.setMode(filterAmount ? 2 : 0);
                m_search.run(&searcher, 1, 0);
            } else {
                lwtTrace(lwtTraceInfo, childAreaSearchStarted, filterAmount);
                int isWide = request.getFlags() & 1;
                CLwtPoiAreaSearcher searcher(m_source, m_pool, m_texts);
                int type = request.getTypeX();
                int number = request.getTypeY();
                int width = request.m_width;
                searcher.setPosition(type, number, request.getX(), request.getY(), width, isWide);
                m_search.setMode(1);
                m_search.run(&searcher, 1, 0);
            }
            memcpy(&m_request, &request, sizeof m_request);
        }
        const CLwtPoiResultEntry *entry = m_list.findName(request.m_name, 1);
        if (entry) {
            cache->sendDetails(request, entry);
            return;
        }
    }
    failLwtPoiRequest(request);
}
