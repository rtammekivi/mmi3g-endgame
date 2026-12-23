#ifndef CLWTPOISEARCHMANAGER_H
#define CLWTPOISEARCHMANAGER_H

#pragma interface

#include "CLwtJobBase.h"
#include "CLwtPoiResultHandlers.h"
#include "CLwtPoiSearch.h"
#include "CLwtPoiSearchResult.h"

class CISLitDatabaseIterator;

class CRouteWay {
public:
    void openCurrent() __asm__("FUN_08ecdb84");
    int check() __asm__("FUN_08ecce40");
    int getNumber() __asm__("FUN_08ecd500");
    unsigned getLink() __asm__("FUN_08ecd214");
    unsigned moveToNextLink() __asm__("FUN_08ecd2a8");

private:
    int m_values[222];
};

struct SLwtPoiCommand {
    int m_values[3];
    unsigned m_kind;
};

class CLwtPoiSearchManager : public CLwtJobBase {
public:
    typedef void (CLwtPoiSearchManager::*Handler)(const SLwtPoiRequest &request);

    struct SHandler {
        Handler m_handler;
    };

    enum { DefaultWidth = 2500, NoRoute = 0 };

    CLwtPoiSearchManager(CNavDataQueue *queue);
    virtual ~CLwtPoiSearchManager();
    int init() __asm__("FUN_08f1c7d8");
    void allocate(unsigned amount) __asm__("FUN_08f1c88c");
    void release() __asm__("FUN_08f1c91c");
    Handler getHandler(const SLwtPoiMessage *message, SLwtPoiRequest &request) __asm__("FUN_08f1cb60");
    int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f1cc3c");
    int checkRequest(CNavDataQueue *queue) __asm__("FUN_08f1ccec");
    void getTypes(const SLwtPoiRequest &request) __asm__("FUN_08f1cf20");
    int openRoute(CRouteWay *way) __asm__("FUN_08f1d424");
    int getRouteNumber() __asm__("FUN_08f1d47c");
    void getAttributeTypes(const SLwtPoiRequest &request) __asm__("FUN_08f1d154");
    void startRouteSearch(const SLwtPoiRequest &request) __asm__("FUN_08f1d4a0");
    int findRoutePosition(CRouteWay *way, int distance, int *x, int *y) __asm__("FUN_08f1d7a4");
    void startSearch(const SLwtPoiRequest &request) __asm__("FUN_08f1d84c");
    void startNameSearch(const SLwtPoiRequest &request) __asm__("FUN_08f1dc1c");
    void getPositionDetails(const SLwtPoiRequest &request) __asm__("FUN_08f1dd58");
    void handleChildRequest(const SLwtPoiRequest &request) __asm__("FUN_08f1dea8");

private:
    const SLwtPoiMessage *m_message;
    int m_routeAccess;
    CISLitSearchPool *m_pool;
    CLwtPoiDatabase *m_texts;
    void *m_source;
    CLwtPoiSearch m_search;
    CISLitDatabaseIterator *m_iterator;
    CLwtPoiTypeSearcher *m_typeSearcher;
    SLwtPoiRequest m_request;
    int m_route;
    CLwtPoiResultList m_list;
    int m_hasPositions;
};

#endif
